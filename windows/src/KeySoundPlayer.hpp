// KeySoundPlayer.hpp — Windows audio output for the optional keyboard sounds.
//
// Uses the classic waveOut API (winmm, present on Windows 7+) with three 10 ms buffers.
// The device is opened on the first sound and closed again after a short idle period,
// so nothing holds the audio endpoint while the sounds are off or the user isn't typing.
#pragma once

#include "../../shared/KeySound.hpp"

#include <windows.h>
#include <mmsystem.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>

class KeySoundPlayer {
public:
    ~KeySoundPlayer() { shutdown(); }

    // Switch type / volume from settings. Cheap when nothing changed.
    void configure(int profile, int volume) {
        std::lock_guard<std::mutex> lock(cfgMutex_);
        bank_.setProfile(keysound::profileFromInt(profile));
        gain_ = keysound::volumeGain(volume);
    }

    // Purring mode / volume from settings.
    void configurePurr(int mode, int volume) {
        float target, gain;
        {
            std::lock_guard<std::mutex> lock(cfgMutex_);
            purrMode_ = keysound::purrModeFromInt(mode);
            purrGain_ = keysound::volumeGain(volume);
            if (purrMode_ == keysound::PurrMode::Off) lastPurrTarget_ = 0.0f;
            target = (purrMode_ == keysound::PurrMode::Off) ? 0.0f : lastPurrTarget_;
            gain = purrGain_;
        }
        mixer_.setPurr(target, gain);
        if (target > 1e-4f && gain > 1e-5f) wakeAudio();
    }

    // Drive continuous purr envelope from cat mood values.
    void updatePurrMood(float petIntensity, float sleepiness, float lieIntensity,
                        float angerIntensity, float dizzyIntensity, float scruffDizzyIntensity) {
        float target, gain;
        {
            std::lock_guard<std::mutex> lock(cfgMutex_);
            target = keysound::purrTargetLevel(purrMode_, petIntensity, sleepiness, lieIntensity,
                                               angerIntensity, dizzyIntensity, scruffDizzyIntensity);
            lastPurrTarget_ = target;
            gain = purrGain_;
        }
        mixer_.setPurr(target, gain);
        if (target > 1e-4f && gain > 1e-5f) wakeAudio();
    }

    void previewPurr() {
        float gain;
        {
            std::lock_guard<std::mutex> lock(cfgMutex_);
            if (purrMode_ == keysound::PurrMode::Off) return;
            gain = purrGain_;
        }
        if (gain <= 1e-5f) return;
        mixer_.triggerPurrPreview(gain);
        wakeAudio();
    }

    void keyDown(bool wide) { play(true, wide); }
    void keyUp(bool wide) { play(false, wide); }

    // Short press + release, used when the user picks a switch type in settings.
    void preview() {
        play(true, false);
        std::thread([this] {
            std::this_thread::sleep_for(std::chrono::milliseconds(90));
            play(false, false);
        }).detach();
    }

    void shutdown() {
        {
            std::lock_guard<std::mutex> lock(threadMutex_);
            stop_ = true;
        }
        wake_.notify_all();
        if (thread_.joinable()) thread_.join();
    }

private:
    static constexpr int kChunk = 480;    // 10 ms at 48 kHz
    static constexpr int kBuffers = 3;

    void wakeAudio() {
        {
            std::lock_guard<std::mutex> lock(threadMutex_);
            if (stop_ || unavailable_) return;
            if (!thread_.joinable()) thread_ = std::thread([this] { run(); });
        }
        wake_.notify_all();
    }

    void play(bool down, bool wide) {
        keysound::ClipPtr clip;
        float gain;
        {
            std::lock_guard<std::mutex> lock(cfgMutex_);
            if (bank_.profile() == keysound::Profile::Off) return;
            clip = bank_.pick(down, wide);
            gain = gain_;
        }
        if (!clip || gain <= 0.0f) return;
        mixer_.trigger(std::move(clip), gain);
        wakeAudio();
    }

    void run() {
        HANDLE done = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        std::vector<int16_t> pcm(static_cast<size_t>(kChunk) * kBuffers);
        WAVEHDR hdr[kBuffers] = {};
        for (;;) {
            {
                std::unique_lock<std::mutex> lock(threadMutex_);
                wake_.wait(lock, [this] { return stop_ || !mixer_.idle(); });
                if (stop_) break;
            }
            WAVEFORMATEX fmt = {};
            fmt.wFormatTag = WAVE_FORMAT_PCM;
            fmt.nChannels = 1;
            fmt.nSamplesPerSec = keysound::kSampleRate;
            fmt.wBitsPerSample = 16;
            fmt.nBlockAlign = 2;
            fmt.nAvgBytesPerSec = keysound::kSampleRate * 2;
            HWAVEOUT wo = nullptr;
            if (!done || waveOutOpen(&wo, WAVE_MAPPER, &fmt, reinterpret_cast<DWORD_PTR>(done), 0,
                                     CALLBACK_EVENT) != MMSYSERR_NOERROR) {
                std::lock_guard<std::mutex> lock(threadMutex_);
                unavailable_ = true;  // no output device: stay silent from now on
                break;
            }
            for (int i = 0; i < kBuffers; ++i) {
                hdr[i] = {};
                hdr[i].lpData = reinterpret_cast<LPSTR>(pcm.data() + static_cast<size_t>(i) * kChunk);
                hdr[i].dwBufferLength = kChunk * sizeof(int16_t);
                waveOutPrepareHeader(wo, &hdr[i], sizeof(WAVEHDR));
                hdr[i].dwFlags |= WHDR_DONE;  // all free to fill
            }
            // Stream while keys sound, then keep the device ~1.5 s for the next burst.
            int silentChunks = 0;
            bool stopping = false;
            while (silentChunks < 150 && !stopping) {
                bool wrote = false;
                for (int i = 0; i < kBuffers; ++i) {
                    if (!(hdr[i].dwFlags & WHDR_DONE)) continue;
                    silentChunks = mixer_.idle() ? silentChunks + 1 : 0;
                    mixer_.renderS16(pcm.data() + static_cast<size_t>(i) * kChunk, kChunk);
                    hdr[i].dwFlags &= ~WHDR_DONE;
                    waveOutWrite(wo, &hdr[i], sizeof(WAVEHDR));
                    wrote = true;
                }
                if (!wrote) WaitForSingleObject(done, 50);
                std::lock_guard<std::mutex> lock(threadMutex_);
                stopping = stop_;
            }
            waveOutReset(wo);
            for (int i = 0; i < kBuffers; ++i) waveOutUnprepareHeader(wo, &hdr[i], sizeof(WAVEHDR));
            waveOutClose(wo);
        }
        if (done) CloseHandle(done);
    }

    std::mutex cfgMutex_;
    keysound::KeySoundBank bank_;
    float gain_ = 0.0f;
    keysound::PurrMode purrMode_ = keysound::PurrMode::PetOrSleep;
    float purrGain_ = keysound::volumeGain(55);
    float lastPurrTarget_ = 0.0f;
    keysound::KeySoundMixer mixer_;

    std::mutex threadMutex_;
    std::condition_variable wake_;
    std::thread thread_;
    bool stop_ = false;
    bool unavailable_ = false;
};
