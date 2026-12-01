// Offscreen Cairo render of the trackpad component (no window, no clock) with the same checks as
// tests/trackpad/main.swift runs on macOS.
//   g++ -std=c++17 -DKUROCAT_SKINSPEC -I linux/src tests/linux-render/render_trackpad.cpp \
//       $(pkg-config --cflags --libs gtk+-3.0 cairo) -o render_trackpad
//   ./render_trackpad OUT_DIR [cat.kurocat] [keyboard.kurokb]
#include <cstdio>
#include <string>
#include <vector>
#include <sys/stat.h>
#include "CatRenderer.hpp"

static constexpr int kScale = 2;
static constexpr int kW = 360 * kScale, kH = 320 * kScale;

static const SkinSpec* gSkin = nullptr;
static const KeyboardSkinSpec* gKbSkin = nullptr;

/// Desk pose with the left paw on the pad's touch point and the right paw typing.
static CatPhysics pose(bool trackpad, Pt touch = {55.0f, 262.0f}) {
    CatPhysics p;
    p.isTrackpadActive = trackpad;
    p.trackpadNib.x.value = touch.x; p.trackpadNib.y.value = touch.y;
    p.leftPaw.x.value = touch.x + 2; p.leftPaw.y.value = touch.y - 3; p.leftPawOnMouse = true;
    p.rightPaw.x.value = 240; p.rightPaw.y.value = 268; p.rightPawTyping = true;
    return p;
}

static std::vector<unsigned char> render(const CatPhysics& p, const std::string& path = "") {
    cairo_surface_t* s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, kW, kH);
    cairo_t* cr = cairo_create(s);
    cairo_scale(cr, kScale, kScale);
    CatSettings settings; settings.showKeyLegends = false;
    if (gKbSkin) CatRenderer::draw(cr, p, settings, *gSkin, *gKbSkin);
    else CatRenderer::draw(cr, p, settings, *gSkin);
    cairo_destroy(cr);
    cairo_surface_flush(s);
    if (!path.empty() && cairo_surface_write_to_png(s, path.c_str()) != CAIRO_STATUS_SUCCESS) {
        std::fprintf(stderr, "cannot write %s\n", path.c_str());
        std::exit(1);
    }
    const unsigned char* data = cairo_image_surface_get_data(s);
    std::vector<unsigned char> px(data, data + (size_t)kW * kH * 4);
    cairo_surface_destroy(s);
    return px;
}

/// Count of differing pixels inside a canvas rect (logical 360×320 coordinates).
static int changedPixels(const std::vector<unsigned char>& a, const std::vector<unsigned char>& b,
                         int x0, int y0, int x1, int y1) {
    int count = 0;
    for (int y = y0 * kScale; y < y1 * kScale; ++y) {
        for (int x = x0 * kScale; x < x1 * kScale; ++x) {
            const size_t i = ((size_t)y * kW + x) * 4;
            if (a[i] != b[i] || a[i + 1] != b[i + 1] || a[i + 2] != b[i + 2] || a[i + 3] != b[i + 3]) ++count;
        }
    }
    return count;
}

#define CHECK(cond, msg) do { if (!(cond)) { std::fprintf(stderr, "FAIL: %s\n", msg); return 1; } } while (0)

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "usage: %s OUT_DIR [cat.kurocat] [keyboard.kurokb]\n", argv[0]); return 2; }
    const std::string out = argv[1];
    mkdir(out.c_str(), 0755);
    SkinSpec cat; KeyboardSkinSpec kb; std::string error;
    if (argc >= 3) {
        CHECK(SkinSpec::loadFile(argv[2], cat, error), ("skin rejected: " + error).c_str());
        gSkin = &cat;
    }
    if (argc >= 4) {
        CHECK(KeyboardSkinSpec::loadFile(argv[3], kb, error), ("keyboard skin rejected: " + error).c_str());
        gKbSkin = &kb;
    }
    if (!gSkin) gSkin = &builtInSkin((CatCoatTheme)0);

    // Geometry: the pad is tilted clockwise and stays clear of the keyboard's left edge (x >= 103).
    const Pt backLeft = CatPhysics::trackpadQuadPoint(0.0f, 0.0f);
    const Pt backRight = CatPhysics::trackpadQuadPoint(1.0f, 0.0f);
    CHECK(backRight.y - backLeft.y > 20.0f, "trackpad is not tilted clockwise");
    CHECK(backRight.x < 103.0f, "trackpad overlaps the keyboard");
    // The pad is the cat's, seen from across the desk: the pointer moving right moves the touch point left,
    // and the pointer moving up moves it toward the viewer (the pad's near edge).
    const Pt left = CatPhysics::trackpadTouch(0.0f, 0.5f), right = CatPhysics::trackpadTouch(1.0f, 0.5f);
    CHECK(right.x < left.x - 40.0f, "pointer right must move the touch point left");
    const Pt top = CatPhysics::trackpadTouch(0.5f, 0.0f), bottom = CatPhysics::trackpadTouch(0.5f, 1.0f);
    CHECK(top.y > bottom.y + 30.0f, "pointer up must move the touch point toward the viewer");

    // The tilted pad covers roughly x 9…100, y 227…298 on the canvas.
    const int px0 = 8, py0 = 226, px1 = 102, py1 = 300;
    const std::vector<unsigned char> idle = render(pose(true), out + "/trackpad-idle.png");

    // A real trackpad shows nothing when clicked: the whole frame must stay pixel-identical.
    CatPhysics p = pose(true); p.mousePressLeft.value = 1.0f;
    CHECK(changedPixels(idle, render(p), 0, 0, 360, 320) == 0, "left click changes the frame");
    p = pose(true); p.mousePressRight.value = 1.0f; p.mousePressMiddle.value = 1.0f;
    CHECK(changedPixels(idle, render(p), 0, 0, 360, 320) == 0, "right / middle click changes the frame");

    // The paw follows the pointer's position on the glass.
    const Pt nearLeft = CatPhysics::trackpadQuadPoint(0.2f, 0.75f);
    const Pt nearRight = CatPhysics::trackpadQuadPoint(0.8f, 0.25f);
    const std::vector<unsigned char> touchLeft = render(pose(true, nearLeft), out + "/trackpad-touch-left.png");
    const std::vector<unsigned char> touchRight = render(pose(true, nearRight), out + "/trackpad-touch-right.png");
    CHECK(changedPixels(touchLeft, touchRight, px0, py0, px1, py1) > 300, "paw does not follow the touch point");

    // Scruff carry: the lifted left paw brings the pad along with the keyboard instead of the mouse.
    p = pose(true); p.scruffDrag.value = 1.0f; p.scruffSwing.value = 0.25f;
    const std::vector<unsigned char> liftPad = render(p, out + "/trackpad-lift.png");
    CatPhysics liftedMouse = pose(false); liftedMouse.scruffDrag.value = 1.0f; liftedMouse.scruffSwing.value = 0.25f;
    CHECK(changedPixels(liftPad, render(liftedMouse), 0, 0, 360, 320) > 400, "lifted cat does not carry the trackpad");

    const std::vector<unsigned char> mouse = render(pose(false), out + "/mouse-reference.png");
    size_t opaque = 0;
    for (size_t i = 3; i < mouse.size(); i += 4) if (mouse[i]) ++opaque;
    CHECK(opaque > 10000, "empty render");
    CHECK(changedPixels(idle, mouse, px0, py0, px1, py1) > 400, "trackpad did not replace the mouse");

    std::printf("PASS: trackpad replaces the mouse, never changes on clicks, follows the pointer and is carried when lifted; wrote 5 frames to %s\n", out.c_str());
    return 0;
}
