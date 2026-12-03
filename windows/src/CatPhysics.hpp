#pragma once
#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <string>
#include <vector>
#include <unordered_map>
#include <random>
#include <algorithm>
#include "KeyMap.hpp"
#include "../../shared/UiLanguage.hpp"
#include "InputEngine.hpp"
#include "../../shared/Gamepad.hpp"
#include "../../shared/SkinSwap.hpp"
#include "../../shared/EdgePeek.hpp"

enum class CatCoatTheme : int {
    ClassicBlack = 0,
    Siamese = 1,
    Shorthair = 2,
    OrangeWhite = 3,
    Dazed = 4,
    Tabby = 5
};

enum class KeyboardTheme : int {
    ClassicMilk = 0,
    MidnightHacker = 1,
    RetroCream = 2
};

enum class EyeColorTheme : int {
    NeonChartreuse = 0,
    SiameseBlue = 1,
    WarmAmber = 2,
    IceCyan = 3,
    SoftAmber = 4,
    ReferenceHazel = 5,
    OliveGold = 6
};

// UI language (CatSettings::language): 0 = 简体中文, 1 = English, 2 = Русский. See shared/UiLanguage.hpp.
enum : int { UI_LANG_ZH = kuro_i18n::LANG_ZH, UI_LANG_EN = kuro_i18n::LANG_EN, UI_LANG_RU = kuro_i18n::LANG_RU };

inline const wchar_t* pickLang(int lang, const wchar_t* zh, const wchar_t* en, const wchar_t* ru) {
    return kuro_i18n::pick(lang, zh, en, ru);
}
inline std::wstring pickLang(int lang, const std::wstring& zh, const std::wstring& en, const std::wstring& ru) {
    switch (kuro_i18n::clampLanguage(lang)) {
        case UI_LANG_EN: return en;
        case UI_LANG_RU: return ru;
        default: return zh;
    }
}

struct CatSettings {
    kuropad::Preferences gamepad;
    bool showKeyBadges = true;
    bool showMouseBadges = true;
    bool showKeyLegends = true;
    bool footEasterEgg = true;
    bool tailEasterEgg = true;
    bool keyboardMarquee = true;
    int keySoundProfile = 0; // keysound::Profile: 0 = off, 1 = linear, 2 = tactile, 3 = clicky, 4 = mahjong
    int keySoundVolume = 60; // 0..100
    int purrMode = 1;        // keysound::PurrMode: 0 = off, 1 = pet/sleep (default), 2 = always
    int purrVolume = 55;     // 0..100
    bool skinSwapAnimation = true;
    bool levelKeyboard = true;
    int obsCaptureMode = 0; // 0 = off, 1 = OBS transparent window capture, 2 = OBS green screen (#00FF00)
    bool obsHideDesktop = false;
    bool autoHideFullscreen = false;
    bool autoHeadphonesOnMusic = true;
    bool suppressAutoUpdatePrompt = false;
    std::string lastSeenChangelogVersion;
    int tabletMode = 0; // 0 = auto-detect tablet/stylus, 1 = always tablet, 2 = always mouse
    bool flipHorizontal = false;
    float rotationDeg = 0.0f; // -180..180 degrees
    bool whiteOutline = true;
    bool enableAnger = true;
    bool enableDragAnimation = true;
    int language = UI_LANG_ZH; // persisted as "Language"; "LanguageEnglish" kept for older builds
    bool isEditMode = false; // runtime-only interactive resize & rotate box
    bool petInteraction = true;
    bool alwaysHunt = false;
    bool edgePeek = true;

    bool showsKeyboardMarquee() const { return keyboardMarquee && obsCaptureMode != 2; }
    bool fullClickThrough = false;
    bool alwaysOnTop = true;
    bool runAsAdmin = false; // relaunch elevated so keys typed into admin-level apps/games are visible (UIPI)
    float scale = 1.0f;
    CatCoatTheme coatTheme = CatCoatTheme::ClassicBlack;
    KeyboardTheme keyboardTheme = KeyboardTheme::ClassicMilk;
    EyeColorTheme eyeTheme = EyeColorTheme::NeonChartreuse;
    bool overrideSkinIris = false;
    // Content id (16 hex chars) of the imported .kurocat skin in use; empty = the built-in coatTheme.
    std::string customSkin;
    // Content id (16 hex chars) of the imported .kurokb / keyboard.json skin in use; empty = the built-in keyboardTheme.
    std::string customKeyboard;
    // User-chosen skins directory (UTF-8); empty = default %APPDATA%\KuroCat\skins.
    std::string customSkinsDir;
    int posX = -99999;
    int posY = -99999;

    void loadFromRegistry() {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\KuroCat", 0, KEY_READ, &hKey) != ERROR_SUCCESS) return;
        auto readDword = [&](const wchar_t* name, DWORD defVal) -> DWORD {
            DWORD val = defVal, sz = sizeof(val);
            if (RegQueryValueExW(hKey, name, nullptr, nullptr, (LPBYTE)&val, &sz) == ERROR_SUCCESS) return val;
            return defVal;
        };
        gamepad.mode = std::clamp(static_cast<int>(readDword(L"GamepadMode",0)),0,4);
        gamepad.fallback = std::clamp(static_cast<int>(readDword(L"GamepadDefault",0)),0,3);
        DWORD layoutBytes = 0;
        DWORD layoutType = 0;
        if (RegQueryValueExA(hKey,"GamepadLayouts",nullptr,&layoutType,nullptr,&layoutBytes) == ERROR_SUCCESS &&
            layoutType == REG_SZ && layoutBytes > 0 && layoutBytes <= 32768) {
            std::string layouts(layoutBytes,'\0');
            if (RegQueryValueExA(hKey,"GamepadLayouts",nullptr,&layoutType,
                                 reinterpret_cast<LPBYTE>(layouts.data()),&layoutBytes) == ERROR_SUCCESS) {
                gamepad.load(layouts.c_str());
            }
        }
        showKeyBadges    = readDword(L"ShowKeyBadges", 1) != 0;
        showMouseBadges  = readDword(L"ShowMouseBadges", 1) != 0;
        showKeyLegends   = readDword(L"ShowKeyLegends", 1) != 0;
        footEasterEgg    = readDword(L"FootEasterEgg", 1) != 0;
        tailEasterEgg    = readDword(L"TailEasterEgg", 1) != 0;
        keyboardMarquee  = readDword(L"KeyboardMarquee", 1) != 0;
        keySoundProfile  = std::clamp(static_cast<int>(readDword(L"KeySoundProfile", 0)), 0, 4);
        keySoundVolume   = std::clamp(static_cast<int>(readDword(L"KeySoundVolume", 60)), 0, 100);
        purrMode         = std::clamp(static_cast<int>(readDword(L"PurrMode", 1)), 0, 2);
        purrVolume       = std::clamp(static_cast<int>(readDword(L"PurrVolume", 55)), 0, 100);
        skinSwapAnimation = readDword(L"SkinSwapAnimation", 1) != 0;
        levelKeyboard    = readDword(L"LevelKeyboard", 1) != 0;
        KeyboardLayout::levelKeyboard() = levelKeyboard;
        obsCaptureMode   = std::clamp((int)readDword(L"OBSCaptureMode", 0), 0, 2);
        obsHideDesktop   = readDword(L"OBSHideDesktop", 0) != 0;
        autoHideFullscreen = readDword(L"AutoHideFullscreen", 0) != 0;
        autoHeadphonesOnMusic = readDword(L"AutoHeadphonesOnMusic", 1) != 0;
        suppressAutoUpdatePrompt = readDword(L"SuppressAutoUpdatePrompt", 0) != 0;
        {
            wchar_t clBuf[32] = {0};
            DWORD type = 0, sz = sizeof(clBuf) - sizeof(wchar_t);
            lastSeenChangelogVersion.clear();
            if (RegQueryValueExW(hKey, L"LastSeenChangelogVersion", nullptr, &type, (LPBYTE)clBuf, &sz) == ERROR_SUCCESS && type == REG_SZ) {
                for (int i = 0; clBuf[i]; ++i) lastSeenChangelogVersion.push_back((char)clBuf[i]);
            }
        }
        tabletMode       = std::clamp((int)readDword(L"TabletMode", 0), 0, 2);
        flipHorizontal   = readDword(L"FlipHorizontal", 0) != 0;
        {
            int rotTenths = (int)readDword(L"RotationTenths", 0);
            rotationDeg = std::clamp((float)rotTenths / 10.0f, -180.0f, 180.0f);
        }
        whiteOutline     = readDword(L"WhiteOutline", 1) != 0;
        enableAnger      = readDword(L"EnableAnger", 1) != 0;
        enableDragAnimation = readDword(L"EnableDragAnimation", 1) != 0;
        {
            DWORD lang = readDword(L"Language", 0xFFFFFFFFu);
            language = (lang <= (DWORD)UI_LANG_RU) ? (int)lang : (readDword(L"LanguageEnglish", 0) != 0 ? UI_LANG_EN : UI_LANG_ZH);
            kuro_i18n::currentLanguage() = language;
        }
        petInteraction   = readDword(L"PetInteraction", 1) != 0;
        alwaysHunt       = readDword(L"AlwaysHunt", 0) != 0;
        edgePeek         = readDword(L"EdgePeek", 1) != 0;
        fullClickThrough = readDword(L"FullClickThrough", 0) != 0;
        alwaysOnTop      = readDword(L"AlwaysOnTop", 1) != 0;
        runAsAdmin       = readDword(L"RunAsAdmin", 0) != 0;
        scale            = std::clamp((float)readDword(L"ScalePct", 100) / 100.0f, 0.45f, 2.50f);
        coatTheme        = (CatCoatTheme)std::clamp((int)readDword(L"CoatTheme", 0), 0, static_cast<int>(CatCoatTheme::Tabby));
        keyboardTheme    = (KeyboardTheme)std::clamp((int)readDword(L"KeyboardTheme", 0), 0, 2);
        eyeTheme         = (EyeColorTheme)std::clamp((int)readDword(L"EyeTheme", 0), 0, (int)EyeColorTheme::OliveGold);
        overrideSkinIris = readDword(L"OverrideSkinIris", 0) != 0;
        {
            wchar_t buf[32] = {0};
            DWORD type = 0, sz = sizeof(buf) - sizeof(wchar_t);
            customSkin.clear();
            if (RegQueryValueExW(hKey, L"CustomSkin", nullptr, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && type == REG_SZ) {
                for (int i = 0; buf[i] && i < 16; ++i) {
                    wchar_t c = buf[i];
                    if (!((c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f'))) { customSkin.clear(); break; }
                    customSkin += (char)c;
                }
                if (customSkin.size() != 16) customSkin.clear();
            }
        }
        {
            wchar_t buf[32] = {0};
            DWORD type = 0, sz = sizeof(buf) - sizeof(wchar_t);
            customKeyboard.clear();
            if (RegQueryValueExW(hKey, L"CustomKeyboard", nullptr, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && type == REG_SZ) {
                for (int i = 0; buf[i] && i < 16; ++i) {
                    wchar_t c = buf[i];
                    if (!((c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f'))) { customKeyboard.clear(); break; }
                    customKeyboard += (char)c;
                }
                if (customKeyboard.size() != 16) customKeyboard.clear();
            }
        }
        {
            wchar_t pathBuf[1024] = {0};
            DWORD type = 0, sz = sizeof(pathBuf) - sizeof(wchar_t);
            customSkinsDir.clear();
            if (RegQueryValueExW(hKey, L"CustomSkinsDir", nullptr, &type, (LPBYTE)pathBuf, &sz) == ERROR_SUCCESS && type == REG_SZ && pathBuf[0]) {
                int len = WideCharToMultiByte(CP_UTF8, 0, pathBuf, -1, nullptr, 0, nullptr, nullptr);
                if (len > 1) {
                    customSkinsDir.assign((size_t)(len - 1), '\0');
                    WideCharToMultiByte(CP_UTF8, 0, pathBuf, -1, &customSkinsDir[0], len, nullptr, nullptr);
                }
            }
        }
        DWORD hasPos     = readDword(L"HasPos", 0);
        if (hasPos) {
            posX = (int)readDword(L"PosX", 0);
            posY = (int)readDword(L"PosY", 0);
        }
        RegCloseKey(hKey);
    }

    void saveToRegistry() const {
        HKEY hKey = nullptr;
        if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\KuroCat", 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) return;
        auto writeDword = [&](const wchar_t* name, DWORD val) {
            RegSetValueExW(hKey, name, 0, REG_DWORD, (const BYTE*)&val, sizeof(val));
        };
        writeDword(L"GamepadMode",gamepad.mode);
        writeDword(L"GamepadDefault",gamepad.fallback);
        const auto layouts = gamepad.serialized();
        RegSetValueExA(hKey,"GamepadLayouts",0,REG_SZ,
                       reinterpret_cast<const BYTE*>(layouts.c_str()),static_cast<DWORD>(layouts.size()+1));
        writeDword(L"ShowKeyBadges", showKeyBadges ? 1 : 0);
        writeDword(L"ShowMouseBadges", showMouseBadges ? 1 : 0);
        writeDword(L"ShowKeyLegends", showKeyLegends ? 1 : 0);
        writeDword(L"FootEasterEgg", footEasterEgg ? 1 : 0);
        writeDword(L"TailEasterEgg", tailEasterEgg ? 1 : 0);
        writeDword(L"KeyboardMarquee", keyboardMarquee ? 1 : 0);
        writeDword(L"KeySoundProfile", static_cast<DWORD>(keySoundProfile));
        writeDword(L"KeySoundVolume", static_cast<DWORD>(keySoundVolume));
        writeDword(L"PurrMode", static_cast<DWORD>(purrMode));
        writeDword(L"PurrVolume", static_cast<DWORD>(purrVolume));
        writeDword(L"SkinSwapAnimation", skinSwapAnimation ? 1 : 0);
        writeDword(L"LevelKeyboard", levelKeyboard ? 1 : 0);
        writeDword(L"OBSCaptureMode", (DWORD)obsCaptureMode);
        writeDword(L"OBSHideDesktop", obsHideDesktop ? 1 : 0);
        writeDword(L"AutoHideFullscreen", autoHideFullscreen ? 1 : 0);
        writeDword(L"AutoHeadphonesOnMusic", autoHeadphonesOnMusic ? 1 : 0);
        writeDword(L"SuppressAutoUpdatePrompt", suppressAutoUpdatePrompt ? 1 : 0);
        {
            std::wstring clW(lastSeenChangelogVersion.begin(), lastSeenChangelogVersion.end());
            RegSetValueExW(hKey, L"LastSeenChangelogVersion", 0, REG_SZ, (const BYTE*)clW.c_str(), (DWORD)((clW.size() + 1) * sizeof(wchar_t)));
        }
        writeDword(L"TabletMode", (DWORD)tabletMode);
        writeDword(L"FlipHorizontal", flipHorizontal ? 1 : 0);
        writeDword(L"RotationTenths", (DWORD)(int)std::lround(std::clamp(rotationDeg, -180.0f, 180.0f) * 10.0f));
        writeDword(L"WhiteOutline", whiteOutline ? 1 : 0);
        writeDword(L"EnableAnger", enableAnger ? 1 : 0);
        writeDword(L"EnableDragAnimation", enableDragAnimation ? 1 : 0);
        writeDword(L"Language", (DWORD)kuro_i18n::clampLanguage(language));
        writeDword(L"LanguageEnglish", language == UI_LANG_EN ? 1 : 0);
        writeDword(L"PetInteraction", petInteraction ? 1 : 0);
        writeDword(L"AlwaysHunt", alwaysHunt ? 1 : 0);
        writeDword(L"EdgePeek", edgePeek ? 1 : 0);
        writeDword(L"FullClickThrough", fullClickThrough ? 1 : 0);
        writeDword(L"AlwaysOnTop", alwaysOnTop ? 1 : 0);
        writeDword(L"RunAsAdmin", runAsAdmin ? 1 : 0);
        writeDword(L"ScalePct", (DWORD)(scale * 100.0f + 0.5f));
        writeDword(L"CoatTheme", (DWORD)coatTheme);
        writeDword(L"KeyboardTheme", (DWORD)keyboardTheme);
        writeDword(L"EyeTheme", (DWORD)eyeTheme);
        writeDword(L"OverrideSkinIris", overrideSkinIris ? 1 : 0);
        {
            std::wstring id(customSkin.begin(), customSkin.end());
            RegSetValueExW(hKey, L"CustomSkin", 0, REG_SZ, (const BYTE*)id.c_str(), (DWORD)((id.size() + 1) * sizeof(wchar_t)));
        }
        {
            std::wstring id(customKeyboard.begin(), customKeyboard.end());
            RegSetValueExW(hKey, L"CustomKeyboard", 0, REG_SZ, (const BYTE*)id.c_str(), (DWORD)((id.size() + 1) * sizeof(wchar_t)));
        }
        {
            std::wstring dirW;
            if (!customSkinsDir.empty()) {
                int len = MultiByteToWideChar(CP_UTF8, 0, customSkinsDir.data(), (int)customSkinsDir.size(), nullptr, 0);
                if (len > 0) {
                    dirW.assign((size_t)len, L'\0');
                    MultiByteToWideChar(CP_UTF8, 0, customSkinsDir.data(), (int)customSkinsDir.size(), &dirW[0], len);
                }
            }
            RegSetValueExW(hKey, L"CustomSkinsDir", 0, REG_SZ, (const BYTE*)dirW.c_str(), (DWORD)((dirW.size() + 1) * sizeof(wchar_t)));
        }
        if (posX != -99999 && posY != -99999) {
            writeDword(L"HasPos", 1);
            writeDword(L"PosX", (DWORD)posX);
            writeDword(L"PosY", (DWORD)posY);
        }
        RegCloseKey(hKey);
    }

    static std::string todayDateString() {
        SYSTEMTIME st = {};
        GetLocalTime(&st);
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%04u-%02u-%02u", st.wYear, st.wMonth, st.wDay);
        return buf;
    }

    static void loadStatsFromRegistry(std::string& day, int& todayKeys, int& petCount) {
        day = todayDateString();
        todayKeys = 0;
        petCount = 0;
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\KuroCat", 0, KEY_READ, &hKey) != ERROR_SUCCESS) return;
        DWORD val = 0, sz = sizeof(val);
        if (RegQueryValueExW(hKey, L"PetCount", nullptr, nullptr, (LPBYTE)&val, &sz) == ERROR_SUCCESS) {
            petCount = (int)val;
        }
        wchar_t dayBuf[32] = {0};
        DWORD type = 0, dsz = sizeof(dayBuf) - sizeof(wchar_t);
        std::string savedDay;
        if (RegQueryValueExW(hKey, L"StatsDay", nullptr, &type, (LPBYTE)dayBuf, &dsz) == ERROR_SUCCESS && type == REG_SZ) {
            for (int i = 0; dayBuf[i] && i < 16; ++i) savedDay += (char)dayBuf[i];
        }
        if (savedDay == day) {
            sz = sizeof(val);
            if (RegQueryValueExW(hKey, L"TodayKeys", nullptr, nullptr, (LPBYTE)&val, &sz) == ERROR_SUCCESS) {
                todayKeys = (int)val;
            }
        }
        RegCloseKey(hKey);
    }

    static void saveStatsToRegistry(const std::string& day, int todayKeys, int petCount) {
        HKEY hKey = nullptr;
        if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\KuroCat", 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) return;
        DWORD kVal = (DWORD)std::max(0, todayKeys);
        DWORD pVal = (DWORD)std::max(0, petCount);
        RegSetValueExW(hKey, L"TodayKeys", 0, REG_DWORD, (const BYTE*)&kVal, sizeof(kVal));
        RegSetValueExW(hKey, L"PetCount", 0, REG_DWORD, (const BYTE*)&pVal, sizeof(pVal));
        std::wstring wday(day.begin(), day.end());
        RegSetValueExW(hKey, L"StatsDay", 0, REG_SZ, (const BYTE*)wday.c_str(), (DWORD)((wday.size() + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
    }
};

struct Spring1D {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;

    explicit Spring1D(float v = 0.0f) : value(v), velocity(0.0f), target(v) {}

    void step(float dt, float stiffness = 260.0f, float damping = 22.0f) {
        float force = (target - value) * stiffness;
        float damp = velocity * damping;
        velocity += (force - damp) * dt;
        value += velocity * dt;
    }
};

struct Spring2D {
    Spring1D x;
    Spring1D y;

    explicit Spring2D(Pt p = {0.0f, 0.0f}) : x(p.x), y(p.y) {}
    Pt point() const { return { x.value, y.value }; }
    void setTarget(Pt p) { x.target = p.x; y.target = p.y; }
    void step(float dt, float stiffness = 340.0f, float damping = 25.0f) {
        x.step(dt, stiffness, damping);
        y.step(dt, stiffness, damping);
    }
};

struct FloatingKeycap {
    std::wstring label;
    Pt position;
    Pt velocity;
    float age = 0.0f;
    float lifetime = 1.25f;
    float rotation = 0.0f;
};

struct PurrSparkle {
    Pt position;
    Pt velocity;
    float age = 0.0f;
    float lifetime = 0.9f;
    bool isSleepZ = false;
};

class CatPhysics {
public:
    static constexpr float CanvasWidth  = 360.0f;
    static constexpr float CanvasHeight = 320.0f;
    static constexpr Pt SeatAnchor      = { 184.0f, 226.0f };
    static constexpr Pt LeftPawRest     = { 164.0f, 235.0f };
    static constexpr Pt RightPawRest    = { 204.0f, 235.0f };
    static constexpr Pt HindFootRest    = { 214.0f, 234.0f };
    static constexpr Pt MouseBaseCenter = { 78.0f, 258.0f };

    Spring2D leftPaw{LeftPawRest};
    Spring2D rightPaw{RightPawRest};
    Spring2D hindFoot{HindFootRest};
    Spring1D hindFootActive{0.0f};
    Spring2D tailTip{{275.0f, 196.0f}};
    Spring1D tailTyping{0.0f};
    Spring2D tailFlick{{0.0f, 0.0f}};
    Spring1D tailCurl{0.0f};
    Spring1D tailAgility{0.0f};
    float tailFlickHold = 0.0f;
    float tailFlickCooldown = 0.0f;
    // Keyboard marquee: normalized position (0..1) of the light head, plus its speed boost.
    float marqueePhase = 0.0f;
    // Skin-swap transition: new cat slides in, bumps heads, old cat slides out (shared/SkinSwap.hpp).
    skinswap::Tracker skinSwap;
    bool isSkinSwapping() const { return skinSwap.active(); }
    Spring1D marqueeBoost{0.0f};

    Spring1D bodyShiftX{0.0f};
    Spring1D bodyTilt{0.0f};
    Spring1D bodySquash{1.0f};
    Spring1D headTilt{0.0f};
    Spring1D headYaw{0.0f};
    Spring1D headPitch{0.0f};
    Spring1D headOffsetY{0.0f};
    Spring1D earFold{0.0f};
    Spring1D earTwitch{0.0f};

    Spring2D eyeGaze{{0.0f, 0.0f}};
    Spring1D pupilScale{1.0f};
    Spring1D huntIntensity{0.0f};
    Spring1D scruffDrag{0.0f};
    Spring1D edgePeek{0.0f};
    Spring1D edgePeekHang{0.0f};
    Spring1D edgePeekPaws{0.0f};
    Spring1D edgePeekReveal{0.0f};
    float edgePeekTarget = 0.0f;
    float edgePeekHangTarget = 0.0f;
    float edgePeekRevealTarget = 0.0f;
    /// Work-area edge the cat is parked on (edgepeek::kEdge*), 0 when it is not peeking.
    int edgePeekEdge = 0;
    /// Canvas-space distance from the head centre to that edge; the renderers mask against it.
    float edgePeekBoundary = 0.0f;
    /// Client origin of the parked pose, without the mouse-reveal offset, so leaning out can
    /// never be mistaken for the user dragging the cat away from the edge.
    int edgePeekBaseX = 0;
    int edgePeekBaseY = 0;
    /// Where the window was left last frame, so an outside move (game, OS, display change) can
    /// be told apart from our own reveal offset and re-anchor the parked pose.
    int edgePeekLastX = 0;
    int edgePeekLastY = 0;
    bool edgePeekHold = false;
    Spring1D scruffSwing{0.0f};
    Spring1D scruffSwingY{0.0f};
    Spring1D scruffTailSwing{0.0f};
    Spring1D lieIntensity{0.0f};
    Spring1D angerIntensity{0.0f};
    Spring1D dizzyIntensity{0.0f};
    float dizzyPhase = 0.0f;
    Spring1D scruffDizzyIntensity{0.0f};
    bool isScruffDragging_ = false;
    float scruffDragDx_ = 0.0f;
    float scruffDragDy_ = 0.0f;
    float scruffDragAccumX_ = 0.0f;
    float scruffDragAccumY_ = 0.0f;
    float scruffShakeDuration = 0.0f;
    Pt scruffShakeDir_{0.0f, 0.0f};
    float scruffShakeLastReversal_ = -100.0f;
    float scruffDizzyTimer_ = 0.0f;
    bool scruffStartedHoldingPen = false;
    Pt scruffPenStartNib{60.0f, 261.0f};
    float scruffPenStartAngle = -2.45f;
    float fastMouseDuration_ = 0.0f;
    float dizzyTimer_ = 0.0f;
    float fastTypeAccum_ = 0.0f;
    float angerBurstTimer_ = 0.0f;
    float angerCooldown_ = 0.0f;
    Spring2D mouseOffset{{0.0f, 0.0f}};
    Spring1D mousePressLeft{0.0f};
    Spring1D mousePressRight{0.0f};
    Spring1D mousePressMiddle{0.0f};

    static constexpr float StylusBarrelGripDistance = 18.15f;
    static constexpr float StylusBaseAngle = -2.45f;

    float stylusAngle() const {
        return StylusBaseAngle + tabletPenTilt.value;
    }

    Pt stylusPawGrip() const {
        Pt nib = tabletNib.point();
        float ang = stylusAngle();
        return {
            nib.x + std::cos(ang) * StylusBarrelGripDistance,
            nib.y + std::sin(ang) * StylusBarrelGripDistance
        };
    }

    static Pt tabletQuadPoint(float u, float v) {
        constexpr Pt tl = { 18.0f, 235.0f }, tr = { 94.0f, 240.0f };
        constexpr Pt bl = { 13.0f, 284.0f }, br = { 91.0f, 289.0f };
        float topX = tl.x + (tr.x - tl.x) * u, topY = tl.y + (tr.y - tl.y) * u;
        float botX = bl.x + (br.x - bl.x) * u, botY = bl.y + (br.y - bl.y) * u;
        return { topX + (botX - topX) * v, topY + (botY - topY) * v };
    }

    struct TabletStrokePoint { Pt point; float age = 0.0f; };
    bool isTabletActive = false;
    Spring2D tabletNib{{60.0f, 261.0f}};
    Spring1D tabletPenPress{0.0f};
    Spring1D tabletPenTilt{0.0f};
    std::vector<TabletStrokePoint> tabletTrail;

    bool leftPawOnMouse = false;
    bool leftPawTyping = false;
    bool rightPawTyping = false;

    // Video-2 Xiao Douni independent signed slap arm springs (-1 = slammed on key, 0 = ready, +1 = high windup)
    int douniSlapSide = 0;
    float douniSlapTimer = 0.0f;
    double douniLastLeftKeyTime = -10.0;
    double douniLastRightKeyTime = -10.0;
    Spring1D douniLeftRaise{0.0f};
    Spring1D douniRightRaise{0.0f};
    Spring2D douniLeftKeyTarget{{318.0f, 422.0f}};
    Spring2D douniRightKeyTarget{{512.0f, 462.0f}};
    Spring1D douniMouseBlend{0.0f};
    Spring1D douniLoafBlend{0.0f};
    float scruffHoldTime = 0.0f;
    float scruffDropTimer = 0.0f;
    // Disney 12-principles tactile keyboard impact recoil, tilt shudder & keycap spark burst
    Spring1D kbImpactY{0.0f};
    Spring1D kbImpactTilt{0.0f};
    float kbSparkTimer = 0.0f;
    PhysicalKey kbSparkKey = PhysicalKey::None;

    std::unordered_map<PhysicalKey, float> keyGlow;
    std::vector<FloatingKeycap> floatingKeycaps;
    std::vector<PurrSparkle> sparkles;

    float time = 0.0f;
    float tailPhase = 0.0f;

    float petHeadIntensity = 0.0f;
    float petBodyIntensity = 0.0f;
    int totalPetSessions = 0;
    float sleepiness = 0.0f;
    bool isMusicPlaying = false;
    kuropad::Pose gamepad;
    double lastGamepadActivity = 0;
    bool hadGamepad = false;
    bool gamepadConnected() const { return gamepad.layout > 0; }
    bool holdsGamepad() const {
        return !edgePeekHold && gamepadConnected() && scruffDrag.value <= 0.005f &&
               lieIntensity.value <= 0.22f && sleepiness < 0.45f && dizzyIntensity.value <= 0.10f;
    }
    float musicIntensity = 0.0f;
    float musicPhase = 0.0f;
    float yawnAmount = 0.0f;
    float yawnTimer_ = 0.0f;
    bool isYawning_ = false;
    bool hasYawnedThisIdle_ = false;

    bool passwordFieldFocused = false;

    void setPasswordFieldFocused(bool focused) {
        if (focused && !passwordFieldFocused) {
            floatingKeycaps.clear();
            keyGlow.clear();
            kbSparkTimer = 0.0f;
        }
        passwordFieldFocused = focused;
    }

    float effectiveEyeClosure() const {
        if (passwordFieldFocused) return 1.0f;
        float petClose = std::max(petHeadIntensity, petBodyIntensity * 0.62f);
        float sleepClose = std::max(sleepiness * 0.92f, yawnAmount * 0.96f);
        return std::min(1.0f, std::max(blinkProgress_, std::max(petClose, sleepClose)));
    }

    float blinkProgress() const { return blinkProgress_; }
    float breathingOffset() const { return std::sin(time * 2.1f) * 1.6f; }
    bool isHappyClosedEyes() const { return passwordFieldFocused || petHeadIntensity > 0.45f; }
    bool isBlissfulSquint() const { return petBodyIntensity > 0.35f && !isHappyClosedEyes(); }

    void triggerKeyDown(PhysicalKey key, const CatSettings& settings, bool douniTyping = false,
                        const std::unordered_set<PhysicalKey>* activeKeys = nullptr, const std::wstring& badgeLabel = {}) {
        double now = nowSeconds();
        PhysicalKey vk = visualKeyOf(key);
        keyGlow[vk] = 1.0f;

        Pt pt = KeyboardLayout::canvasPointForKey(vk);
        hasLastTypedPoint_ = true;
        lastTypedPoint_ = pt;

        (void)activeKeys;

        if (edgePeekHold) {
            // Both paws are gripping the ledge. Any keystroke reaction here would move the head
            // sample (the paw snap nudges bodyShiftX, the bob nudges headOffsetY) and the parked
            // window chases it, which reads as the cat shivering on the edge.
            sleepiness = 0.0f;
            return;
        }

        if (prefersViewerLeftPaw(key)) {
            recentLeftKey_ = vk;
            recentLeftTime_ = now;
            leftPaw.y.velocity -= 180.0f;
        } else {
            recentRightKey_ = vk;
            recentRightTime_ = now;
            rightPaw.y.velocity -= 180.0f;
        }

        if (douniTyping && !edgePeekHold) {
            Pt keyPt = KeyboardLayout::v2KeyCellCenter(vk);
            bool useLeft = prefersViewerLeftPaw(vk);
            douniSlapSide = useLeft ? 0 : 1;
            douniSlapTimer = 0.28f;
            douniMouseBlend.target = 0.0f;
            if (douniMouseBlend.value > 0.05f) {
                douniMouseBlend.velocity = std::min(douniMouseBlend.velocity, -14.0f);
            }
            douniLoafBlend.target = 0.0f;
            float angerBoost = 1.0f + std::clamp(angerIntensity.value, 0.0f, 1.0f) * 0.35f;
            if (useLeft) {
                bool chordOther = (now - douniLastRightKeyTime) < 0.035;
                douniLastLeftKeyTime = now;
                douniLeftKeyTarget.setTarget(keyPt);
                // Independent signed spring (-1 = slam on keycap, +1 = flung high):
                // On rapid same-side repeat, visibly pop up (+0.50) then whip down so EVERY keystroke re-slaps cleanly!
                if (douniLeftRaise.value < -0.15f) {
                    douniLeftRaise.value = 0.50f;
                    douniLeftRaise.velocity = -15.5f * angerBoost;
                } else {
                    douniLeftRaise.velocity = -22.0f * angerBoost;
                }
                douniLeftRaise.target = -1.0f;
                if (!chordOther) {
                    douniRightRaise.target = 1.02f;
                    douniRightRaise.velocity = std::max(douniRightRaise.velocity + 6.0f, 17.0f * angerBoost);
                }
                leftPaw.y.velocity += 220.0f;
            } else {
                bool chordOther = (now - douniLastLeftKeyTime) < 0.035;
                douniLastRightKeyTime = now;
                douniRightKeyTarget.setTarget(keyPt);
                if (douniRightRaise.value < -0.15f) {
                    douniRightRaise.value = 0.50f;
                    douniRightRaise.velocity = -15.5f * angerBoost;
                } else {
                    douniRightRaise.velocity = -22.0f * angerBoost;
                }
                douniRightRaise.target = -1.0f;
                if (!chordOther) {
                    douniLeftRaise.target = 1.02f;
                    douniLeftRaise.velocity = std::max(douniLeftRaise.velocity + 6.0f, 17.0f * angerBoost);
                }
                rightPaw.y.velocity += 220.0f;
            }
            // Disney Squash & Stretch + Impact Recoil + Secondary Action on keyboard, cord & ears!
            kbImpactY.velocity += 24.0f * angerBoost;
            kbImpactTilt.velocity += (useLeft ? -10.5f : 10.5f) * angerBoost;
            kbSparkTimer = 0.14f;
            kbSparkKey = vk;
            bodySquash.velocity -= 2.2f;
            headOffsetY.velocity += 44.0f;
            earTwitch.velocity += (useLeft ? -6.5f : 6.5f);
            headTilt.velocity += (useLeft ? -2.8f : 2.8f);
            pupilScale.target = 1.24f;
        } else {
            bodySquash.velocity -= 1.3f;
            earTwitch.velocity += (prefersViewerLeftPaw(key) ? -3.8f : 3.8f);
            headTilt.velocity += (prefersViewerLeftPaw(key) ? -1.4f : 1.4f);
            pupilScale.target = 1.16f;
        }
        sleepiness = 0.0f;

        if (settings.showKeyBadges) {
            spawnFloatingKeycap(badgeLabel.empty() ? keyBadgeLabel(key) : badgeLabel, pt, now);
        }
    }

    void triggerMouseClick(int button, bool isDown, const CatSettings& settings, bool douniSkin = false) {
        sleepiness = 0.0f;
        if (isDown) {
            double now = nowSeconds();
            if (douniSkin) {
                douniSlapTimer = 0.0f;
                douniLeftRaise.target = 0.0f;
                douniRightRaise.target = 0.0f;
                douniLoafBlend.target = 0.0f;
                douniMouseBlend.target = 1.0f;
            }
            if (button == 0) {
                mousePressLeft.value = std::max(mousePressLeft.value, 0.35f);
                mousePressLeft.target = 1.0f;
                leftPaw.y.velocity += 130.0f;
            } else if (button == 1) {
                mousePressRight.value = std::max(mousePressRight.value, 0.35f);
                mousePressRight.target = 1.0f;
                leftPaw.y.velocity += 110.0f;
            } else {
                mousePressMiddle.value = std::max(mousePressMiddle.value, 0.35f);
                mousePressMiddle.target = 1.0f;
                leftPaw.y.velocity += 115.0f;
            }
            pupilScale.target = 1.12f;
            earTwitch.velocity -= 2.2f;
            if (settings.showMouseBadges) {
                std::wstring lbl = (button == 0) ? pickLang(settings.language, L"\u5DE6\u952E", L"LMB", L"ЛКМ")
                                 : (button == 1) ? pickLang(settings.language, L"\u53F3\u952E", L"RMB", L"ПКМ")
                                                 : pickLang(settings.language, L"\u4E2D\u952E", L"MMB", L"СКМ");
                Pt pt = { MouseBaseCenter.x + mouseOffset.point().x, MouseBaseCenter.y + mouseOffset.point().y - 6.0f };
                spawnFloatingKeycap(lbl, pt, now);
            }
        } else {
            if (button == 0) mousePressLeft.target = 0.0f;
            else if (button == 1) mousePressRight.target = 0.0f;
            else mousePressMiddle.target = 0.0f;
        }
    }

    void setDragging(bool dragging, float dragDx = 0.0f, float dragDy = 0.0f) {
        bool wasDragging = isScruffDragging_;
        isScruffDragging_ = dragging;
        if (dragging) {
            if (!wasDragging) {
                scruffHoldTime = 0.0f;
                scruffDropTimer = 0.0f;
                scruffDragAccumX_ = 0.0f;
                scruffDragAccumY_ = 0.0f;
                scruffShakeDuration = 0.0f;
                scruffShakeDir_ = { 0.0f, 0.0f };
                scruffShakeLastReversal_ = -100.0f;
                scruffStartedHoldingPen = isTabletActive && leftPawOnMouse;
                scruffPenStartNib = tabletNib.point();
                scruffPenStartAngle = stylusAngle();
            }
            scruffDragAccumX_ += dragDx;
            scruffDragAccumY_ += dragDy;
            sleepiness = 0.0f;
            dizzyTimer_ = 0.0f;
            fastMouseDuration_ = 0.0f;
        } else {
            scruffDragDx_ = 0.0f;
            scruffDragDy_ = 0.0f;
            scruffDragAccumX_ = 0.0f;
            scruffDragAccumY_ = 0.0f;
            if (wasDragging) {
                scruffDropTimer = 0.16f;
                // Cute soft squash bounce when set back down (Video 1 drop settle!)
                bodySquash.velocity -= 2.4f;
                headOffsetY.velocity += 78.0f;
            }
        }
    }

    void updateTailHover(const Pt* cp) {
        if (!cp || tailTyping.value >= 0.25f) return;
        float seatX = SeatAnchor.x + bodyShiftX.value;
        float seatY = SeatAnchor.y;
        float hunt = std::clamp(huntIntensity.value, 0.0f, 1.0f);
        float agility = std::clamp(tailAgility.value, 0.0f, 1.0f);
        float wag1 = std::sin(tailPhase) * (8.0f + hunt * 5.5f + agility * 4.0f);
        float wag2 = std::cos(tailPhase * 1.3f) * (6.0f + hunt * 4.5f + agility * 3.5f);
        float huntDrop = hunt * 14.0f;
        Pt flick = tailFlick.point();
        float curl = tailCurl.value;

        Pt root{seatX + 34.0f, seatY - 6.0f};
        Pt c1{seatX + 64.0f + flick.x * 0.25f, seatY + 2.0f + wag1 * 0.35f + huntDrop * 0.4f + flick.y * 0.22f + curl * 0.35f};
        Pt c2{seatX + 66.0f + wag2 * 0.4f + flick.x * 0.65f - curl * 0.45f, seatY - 26.0f + wag1 * 0.7f + huntDrop + flick.y * 0.60f - curl * 0.55f};
        Pt tip{seatX + 91.0f + wag2 * 0.5f + flick.x, seatY - 30.0f + wag1 * 0.85f + huntDrop + flick.y};

        float bestDist = 1e9f;
        Pt bestPt = tip;
        for (float t : {0.35f, 0.58f, 0.80f, 1.0f}) {
            float u = 1.0f - t;
            Pt pt{
                u*u*u*root.x + 3*u*u*t*c1.x + 3*u*t*t*c2.x + t*t*t*tip.x,
                u*u*u*root.y + 3*u*u*t*c1.y + 3*u*t*t*c2.y + t*t*t*tip.y
            };
            float d = std::hypot(pt.x - cp->x, pt.y - cp->y);
            if (d < bestDist) {
                bestDist = d;
                bestPt = pt;
            }
        }

        if (bestDist < 24.0f) {
            float ax = bestPt.x - cp->x;
            float ay = bestPt.y - cp->y;
            float len = std::hypot(ax, ay);
            if (len < 1.0f) { ax = 0.35f; ay = -0.94f; }
            else { ax /= len; ay /= len; }
            float tx = std::clamp(ax * 32.0f + (ax >= 0.0f ? 6.0f : -4.0f), -24.0f, 36.0f);
            float ty = std::clamp(ay * 40.0f + (ay < 0.0f ? -8.0f : 6.0f), -44.0f, 38.0f);
            tailFlick.setTarget({tx, ty});
            tailCurl.target = (ay >= 0.0f) ? -18.0f : 20.0f;
            if (tailFlickCooldown <= 0.0f) {
                tailFlick.x.velocity += ax * 240.0f;
                tailFlick.y.velocity += ay * 280.0f;
                tailCurl.velocity += (ay >= 0.0f) ? -150.0f : 170.0f;
                earTwitch.velocity += 1.4f;
                tailFlickCooldown = 0.16f;
            }
            tailFlickHold = 0.30f;
            tailAgility.target = 1.0f;
            sleepiness = std::max(0.0f, sleepiness - 0.15f);
        }
    }

    void registerPetStroke(Pt canvasPoint, float delta, bool isHead, const CatSettings& settings) {
        if (!settings.petInteraction) return;
        double now = nowSeconds();
        lastPetTime_ = now;
        sleepiness = 0.0f;

        float energy = std::min(delta / 26.0f, 0.35f);
        if (isHead) {
            petHeadIntensity = std::min(1.0f, petHeadIntensity + energy + 0.08f);
            petBodyIntensity = std::max(petBodyIntensity, petHeadIntensity * 0.6f);
        } else {
            petBodyIntensity = std::min(1.0f, petBodyIntensity + energy + 0.07f);
        }

        petStrokeAccum_ += delta;
        if (!isCurrentlyPetting_ && petStrokeAccum_ > 45.0f) {
            isCurrentlyPetting_ = true;
            totalPetSessions++;
        }

        float dx = (canvasPoint.x - SeatAnchor.x) / 60.0f;
        headTilt.target = std::clamp(dx * 0.16f, -0.18f, 0.18f);
        headOffsetY.velocity += 18.0f;
    }

    void step(float rawDt, const RECT& windowRect, InputEngine& engine, const CatSettings& settings,
              bool douniTyping = false, bool douniSkin = false, bool isClassicBuiltIn = false, bool beagleSkin = false) {
        float dt = std::min(rawDt, 1.0f / 25.0f);
        time += dt;
        edgePeek.target = edgePeekTarget;
        edgePeek.step(dt, 70.0f, 16.0f);
        edgePeekHang.target = edgePeekTarget > 0.5f ? edgePeekHangTarget : 0.0f;
        // The hang is a full 180° swing, so it needs a stiffer spring than the mask itself or
        // the cat visibly spins into place for a second after it latches.
        edgePeekHang.step(dt, 150.0f, 21.0f);
        edgePeekReveal.target = edgePeekRevealTarget;
        edgePeekReveal.step(dt, 110.0f, 20.0f);
        // Paws pop out a touch after the body has gone, and retract first when pulling away.
        edgePeekPaws.target = edgePeek.value > 0.55f ? 1.0f : 0.0f;
        edgePeekPaws.step(dt, edgePeekPaws.target > 0.5f ? 190.0f : 260.0f, 22.0f);
        if (edgePeekHold) floatingKeycaps.clear();
        engine.pollMouse(dt);

        double now = nowSeconds();
        const auto& activeKeys = engine.activeKeys;
        const std::vector<PhysicalKey> noPoseKeys;
        const auto& orderedKeys = edgePeekHold ? noPoseKeys : engine.pressedOrder;
