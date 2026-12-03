// Build & run:
//   c++ -std=c++17 -O2 -Wall -Wextra -I shared tests/edge-peek/edge_peek_test.cpp -o /tmp/edge_peek_test && /tmp/edge_peek_test
#include "EdgePeek.hpp"

#include <cmath>
#include <cstdio>

static int failures = 0;
#define CHECK(cond, ...)                                      \
    do {                                                      \
        if (!(cond)) {                                        \
            std::printf("FAIL %s:%d: ", __FILE__, __LINE__); \
            std::printf(__VA_ARGS__);                         \
            std::printf("\n");                                \
            ++failures;                                       \
        }                                                     \
    } while (0)

static bool near(float a, float b, float eps = 0.05f) { return std::fabs(a - b) <= eps; }

// The renderers rotate the content by the hang angle around the mask anchor, so the mask tests
// sample the same way: a cat-local point (u, v) turned into canvas space.
static void edgePoint(const edgepeek::PeekMask& m, float u, float v, float& x, float& y) {
    const float rad = m.rotationDeg * edgepeek::kDegToRad;
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    x = m.anchorX + u * c - v * s;
    y = m.anchorY + u * s + v * c;
}

static edgepeek::PeekQuery screenQuery(float x, float y, float radius, float radiusY = -1.0f) {
    edgepeek::PeekQuery q;
    q.headX = x;
    q.headY = y;
    q.radiusX = radius;
    q.radiusY = radiusY < 0.0f ? radius : radiusY;
    q.full = {0, 0, 1920, 1080};
    q.work = q.full;
    return q;
}

int main() {
    using namespace edgepeek;

    // Well inside, nothing latches and nothing moves.
    {
        PeekResult r = resolve(screenQuery(500, 500, 80));
        CHECK(r.edge == 0 && r.peekTarget == 0.f && r.hangDeg == 0.f, "interior stays free");
        CHECK(near(r.headX, 500) && near(r.headY, 500), "interior unmoved");
    }
    // The head silhouette has to reach the edge before the peek starts.
    {
        PeekResult far = resolve(screenQuery(120, 500, 80)); // 40px short of touching
        CHECK(far.edge == 0, "no peek before the head touches");
        PeekResult touch = resolve(screenQuery(78, 500, 80)); // 2px past touching
        CHECK(touch.edge == kEdgeLeft && near(touch.peekTarget, 1), "peek starts at contact");
        CHECK(near(touch.headX, kSnapInside), "side parks just inside the edge");
        CHECK(near(touch.boundaryOffset, -kSnapInside), "side boundary on the screen edge");
    }
    // Parked cats hold their edge until dragged clearly back inside. The parked pose sits
    // kLedgeReach inside the edge, so the release has to be measured from there: with the real
    // chin radius the silhouette is already (kLedgeReach - radius) inside when parked, and a
    // release tied to the edge itself would drop the peek on the very next frame.
    {
        PeekQuery q = screenQuery(kSnapInside, 500, 34, 34);
        q.latchedEdge = kEdgeLeft;
        CHECK(resolve(q).edge == kEdgeLeft, "holds at the parked pose");
        q.headX = kSnapInside + kExitPx - 10.f;
        CHECK(resolve(q).edge == kEdgeLeft, "holds until dragged kExitPx back inside");
        q.headX = kSnapInside + kExitPx + 10.f;
        PeekResult gone = resolve(q);
        CHECK(gone.edge == 0, "releases once dragged kExitPx back inside");
        CHECK(near(gone.headX, kSnapInside + kExitPx + 10.f), "released head stays put");
    }
    // One edge only: a corner never reports two, so the head is never tilted.
    {
        PeekResult corner = resolve(screenQuery(60, 60, 80));
        CHECK(corner.edge == kEdgeLeft || corner.edge == kEdgeTop, "corner picks a single edge");
        CHECK(near(corner.headX, kSnapInside) || near(corner.headY, kSnapInside), "corner parks");
    }
    // Every edge parks just inside, and only the top edge hangs.
    {
        PeekResult left = resolve(screenQuery(-200, 500, 80));
        CHECK(left.edge == kEdgeLeft && near(left.hangDeg, 90.f), "left hangs a quarter turn");
        CHECK(near(left.headX, kSnapInside) && near(left.headY, 500), "left parks");
        PeekResult right = resolve(screenQuery(2100, 500, 80));
        CHECK(right.edge == kEdgeRight && near(right.hangDeg, -90.f), "right hangs a quarter turn");
        CHECK(near(right.headX, 1920 - kSnapInside), "right parks");
        CHECK(near(right.boundaryOffset, kSnapInside), "right boundary on the edge");
        PeekResult top = resolve(screenQuery(500, -200, 80));
        CHECK(top.edge == kEdgeTop && top.hangDeg == 180.f, "top hangs");
        CHECK(near(top.headY, kSnapInside), "top parks");
        CHECK(near(top.boundaryOffset, -kSnapInside), "top boundary above the head");
        PeekResult bottom = resolve(screenQuery(500, 1200, 80));
        CHECK(bottom.edge == kEdgeBottom && bottom.hangDeg == 0.f, "bottom upright");
        CHECK(near(bottom.headY, 1080 - kSnapInside), "bottom parks at the taskbar");
        CHECK(near(bottom.boundaryOffset, kSnapInside), "bottom boundary below the head");
    }
    // The mouse pulls the parked cat up out of its hole with a pure content lift, so the latch
    // keeps testing the parked position and can never unlock itself, and the boundary stays on the
    // real screen edge.
    {
        CHECK(near(revealLift(0.f), 0.f), "parked has no lift");
        CHECK(near(revealLift(1.f), kRevealTravel), "full reveal lifts by the travel");
        CHECK(near(revealLift(0.5f), kRevealTravel * 0.5f), "reveal eases");
    }
    // Hovering props the cat up out of its hole: the ellipse opens so the chest shows, but the cut
    // stays exactly on the real screen edge, so the body below it never comes into view.
    {
        CanvasPose p;
        CHECK(near(maskEllipseMix(1.f, 0.f), 1.f), "parked keeps the narrow band");
        CHECK(near(maskEllipseMix(1.f, 1.f), 1.f - kRevealOpen), "reveal opens the ellipse partway");
        CHECK(near(maskEllipseMix(1.f, 0.5f), 1.f - 0.5f * kRevealOpen), "reveal eases the ellipse");
        PeekMask open = peekMask(p, kEdgeBottom, kSnapInside, maskEllipseMix(1.f, 1.f), 0.f, 0.f);
        CHECK(open.useLine && near(open.lineY, p.anchorY + kSnapInside), "reveal keeps the cut on the edge");
        // Parked, only the eye band shows; propping up has to uncover the whole head, ears included.
        PeekMask shut = peekMask(p, kEdgeBottom, kSnapInside, 1.f, 1.f, 0.f);
        CHECK(!maskContains(shut, p.anchorX, p.anchorY - (p.clipTop - 6.f)), "parked hides the ears");
        CHECK(maskContains(open, p.anchorX, p.anchorY - (p.clipTop - 6.f)), "revealed shows the ears");
        CHECK(maskContains(open, p.anchorX, p.anchorY + 20.f - revealLift(1.f)), "revealed shows a slice of chest");
        CHECK(!maskContains(open, p.anchorX, p.anchorY + 120.f), "revealed hides the body");
        CHECK(!maskContains(open, p.anchorX, p.anchorY + 194.f), "revealed never shows the desk");
        CHECK(maskContains(open, p.anchorX, p.anchorY - 55.f - revealLift(1.f)), "the lifted head stays visible");
        // The prop-up has to clear the chin (clipBottom) so the whole head comes out, but stop well
        // short of the torso so the body and desk stay behind the edge.
        CHECK(kRevealTravel > p.clipBottom && kRevealTravel < 80.f, "the prop-up shows the head, not the cat");
    }
    // A shared monitor edge is not an outer edge, so it never peeks.
    {
        ScreenRect neighbour = {1920, 0, 1920, 1080};
        PeekQuery q = screenQuery(1900, 500, 80);
        q.others = &neighbour;
        q.otherCount = 1;
        CHECK(resolve(q).edge == 0, "adjacent monitor blocks the peek");
    }
    // A misaligned neighbour only blocks the span it covers.
    {
        ScreenRect neighbour = {1920, 400, 1920, 1080};
        PeekQuery q = screenQuery(1900, 100, 80);
        q.others = &neighbour;
        q.otherCount = 1;
        CHECK(resolve(q).edge == kEdgeRight, "misaligned neighbour leaves the span outer");
        q.headY = 600;
        CHECK(resolve(q).edge == 0, "covered span is blocked");
    }
    // The taskbar inset is the boundary, not the full monitor.
    {
        PeekQuery q = screenQuery(500, 1010, 80);
        q.work = {0, 0, 1920, 1040};
        PeekResult r = resolve(q);
        CHECK(r.edge == kEdgeBottom && near(r.headY, 1040 - kSnapInside), "parks on the taskbar");
    }
    // A head larger than the work area is centred and never peeks.
    {
        PeekResult r = resolve(screenQuery(10, 10, 1000));
        CHECK(r.edge == 0 && r.peekTarget == 0.f, "oversized head does not peek");
        CHECK(near(r.headX, 960) && near(r.headY, 540), "oversized head is centred");
    }

    // Parked, the mask keeps the eye band plus the boundary, on every edge...
    {
        CanvasPose p;
        const float bandTop = p.clipBottom * kEyeBandChinRatio;
        PeekMask bottom = peekMask(p, kEdgeBottom, kSnapInside, 1.f, 1.f, 0.f);
        CHECK(bottom.active && bottom.useLine && bottom.ny < 0.f, "bottom boundary faces up");
        CHECK(maskContains(bottom, p.anchorX, p.anchorY - 2.f), "keeps the eyes");
        CHECK(!maskContains(bottom, p.anchorX, p.anchorY + kLedgeReach + 40.f), "hides the body below the edge");
        PeekMask top = peekMask(p, kEdgeTop, -kSnapInside, 1.f, 1.f, 180.f);
        CHECK(top.ny > 0.f, "top boundary faces down");
        CHECK(maskContains(top, p.anchorX, p.anchorY + 2.f), "keeps the hanging eyes");
        CHECK(!maskContains(top, p.anchorX, p.anchorY - kLedgeReach - 40.f), "hides the body above the edge");
        PeekMask left = peekMask(p, kEdgeLeft, -kSnapInside, 1.f, 1.f, 90.f);
        CHECK(left.useLine && left.nx > 0.f, "left boundary faces inward");
        CHECK(maskContains(left, p.anchorX + 10, p.anchorY), "left keeps the inside of the boundary");
        CHECK(!maskContains(left, left.lineX - 20.f, p.anchorY), "left drops the outside of the boundary");
        CHECK(!maskContains(left, p.anchorX - kLedgeReach - 40.f, p.anchorY), "left hides the body");
        PeekMask right = peekMask(p, kEdgeRight, kSnapInside, 1.f, 1.f, -90.f);
        CHECK(right.useLine && right.nx < 0.f, "right boundary faces inward");
        CHECK(maskContains(right, p.anchorX - 10, p.anchorY), "right keeps the inside of the boundary");
        CHECK(!maskContains(right, right.lineX + 20.f, p.anchorY), "right drops the outside of the boundary");
        CHECK(!maskContains(right, p.anchorX + kLedgeReach + 40.f, p.anchorY), "right hides the body");
        // The arms start at the cat's shoulders, not at an arbitrary point beside the paw.
        CHECK(near(left.armX[0], p.anchorX - kShoulderHalf) && near(left.armY[0], p.anchorY + kShoulderDrop),
              "left arm starts at the shoulder");
        CHECK(bandTop > 0.f && bandTop < p.clipTop, "the parked band sits below the ears");
    }
    // ...and nothing outside that band, so the head top, chest and desk cannot leak back in.
    {
        CanvasPose p;
        PeekMask m = peekMask(p, kEdgeBottom, 400.f, 1.f, 1.f, 0.f);
        CHECK(maskContains(m, p.anchorX, p.anchorY - 2.f), "keeps the eyes");
        CHECK(!maskContains(m, p.anchorX, p.anchorY - (p.clipTop - 6.f)), "the band closes above the eyes");
        CHECK(!maskContains(m, p.anchorX, p.anchorY + 50), "the band closes below the chin");
        CHECK(!maskContains(m, p.anchorX - 70, p.anchorY), "hides the shoulders");
        PeekMask hung = peekMask(p, kEdgeTop, -400.f, 1.f, 1.f, 180.f);
        CHECK(maskContains(hung, p.anchorX, p.anchorY + 2.f), "hung mask keeps the upside-down eyes");
        CHECK(!maskContains(hung, p.anchorX, p.anchorY + (p.clipTop - 6.f)), "hung band closes above the eyes");
        CHECK(!maskContains(hung, p.anchorX, p.anchorY - 50), "hung band closes below the chin");
    }
    // The body disappears before the peek settles.
    {
        CanvasPose p;
        CHECK(near(maskPeekAmount(0.0f), 0.f), "mask starts open");
        CHECK(near(maskPeekAmount(0.30f), 1.f), "mask closes early");
        CHECK(maskPeekAmount(0.15f) > 0.4f && maskPeekAmount(0.15f) < 0.6f, "mask closes quickly");
        PeekMask open = peekMask(p, kEdgeBottom, kSnapInside, maskPeekAmount(0.f), 0.f, 0.f);
        CHECK(!open.useEllipse, "open mask does not clip the body");
    }
    // Two paws grip the boundary, one either side of the face.
    {
        CanvasPose p;
        PeekMask m = peekMask(p, kEdgeBottom, kSnapInside, 1.f, 1.f, 0.f);
        CHECK(near(m.pawAlpha, 1.f), "paws are visible when parked");
        CHECK(near(m.pawX[0], p.anchorX - kPawOffset) && near(m.pawX[1], p.anchorX + kPawOffset), "paw spread");
        // Paws sit outside the cheek ellipse, so the renderers keep them as their own region,
        // but the boundary still cuts them.
        CHECK((m.pawX[0] - m.lineX) * m.nx + (m.pawY[0] - m.lineY) * m.ny > 0.f, "paw on the visible side");
        CHECK(maskContains(m, m.pawX[0], m.pawY[0]), "mask grows to enclose the paws");
        CHECK(near(m.pawY[0], m.lineY - 2.f), "paw rests on the boundary");
        CHECK((m.pawX[0] - m.lineX) * m.nx + (m.pawY[0] + m.pawR * 1.2f - m.lineY) * m.ny < 0.f,
              "boundary trims the paw");
        PeekMask side = peekMask(p, kEdgeLeft, -kSnapInside, 1.f, 1.f, 0.f);
        CHECK(near(side.pawY[0], p.anchorY - kPawOffset) && near(side.pawY[1], p.anchorY + kPawOffset),
              "side paws stack vertically");
        CHECK(near(side.pawX[0], side.lineX + 2.f), "side paw rests on the boundary");
        CHECK(near(peekMask(p, kEdgeBottom, kSnapInside, 1.f, 0.f, 0.f).pawAlpha, 0.f), "paws fade out");
    }

    // All four edges share one look: only the eye band and the two paws show, nothing past the
    // boundary does, and the paws on the ledge are cut by the boundary itself.
    {
        CanvasPose p;
        struct EdgeCase { int edge; float offset; float rotation; const char* name; };
        const EdgeCase cases[4] = {
            { kEdgeBottom, kSnapInside, 0.f, "bottom" },
            { kEdgeTop, -kSnapInside, 180.f, "top" },
            { kEdgeLeft, -kSnapInside, 90.f, "left" },
            { kEdgeRight, kSnapInside, -90.f, "right" },
        };
        for (const EdgeCase& c : cases) {
            const PeekMask m = peekMask(p, c.edge, c.offset, 1.f, 1.f, c.rotation);
            CHECK(m.active, "%s", c.name);
            float x = 0.f, y = 0.f;
            auto shows = [&](float u, float v) {
                edgePoint(m, u, v, x, y);
                return maskContains(m, x, y);
            };
            char label[96];
            snprintf(label, sizeof(label), "%s: eyes show", c.name);
            CHECK(shows(0.f, -2.f), "%s", label);
            snprintf(label, sizeof(label), "%s: ears stay hidden", c.name);
            CHECK(!shows(0.f, -(p.clipTop - 6.f)), "%s", label);
            snprintf(label, sizeof(label), "%s: chin stays hidden", c.name);
            CHECK(!shows(0.f, 20.f), "%s", label);
            snprintf(label, sizeof(label), "%s: body 40px past the ledge stays hidden", c.name);
            CHECK(!shows(0.f, kLedgeReach + 40.f), "%s", label);
            for (int i = 0; i < 2; ++i) {
                snprintf(label, sizeof(label), "%s: paw %d shows on the visible side", c.name, i);
                CHECK(maskContains(m, m.pawX[i], m.pawY[i]), "%s", label);
                snprintf(label, sizeof(label), "%s: boundary trims paw %d", c.name, i);
                CHECK(!maskContains(m, m.pawX[i] - m.nx * m.pawR * 1.5f, m.pawY[i] - m.ny * m.pawR * 1.5f), "%s", label);
            }
        }
    }

    HeadSample classic;
    CanvasPose pose = poseOf(classic);
    CHECK(near(pose.anchorX, 184) && near(pose.anchorY, 126), "classic anchor");
    CHECK(near(pose.clipRx, 44) && near(pose.clipTop, 56) && near(pose.clipBottom, 34), "classic clip");
    classic.headphones = true;
    pose = poseOf(classic);
    CHECK(near(pose.clipRx, 61) && near(pose.clipTop, 64) && near(pose.clipBottom, 40), "headphone clip");
    classic.headphones = false;
    classic.scruff = 1;
    classic.headOffsetY = -10;
    pose = poseOf(classic);
    CHECK(near(pose.anchorY, 94), "scruff anchor");

    HeadSample douni;
    douni.douniLike = true;
    pose = poseOf(douni);
    CHECK(near(pose.anchorX, 248) && near(pose.anchorY, 124), "douni desk anchor");
    CHECK(near(pose.clipRx, 76) && near(pose.clipTop, 56) && near(pose.clipBottom, 56), "douni desk clip");
    douni.scruff = 1;
    pose = poseOf(douni);
    CHECK(near(pose.anchorX, 156, 0.2f), "douni drag anchor x");
    CHECK(near(pose.anchorY, 123.88f, 0.2f), "douni drag anchor y");

    float x = 0, y = 0;
    mapLook(10, 4, 0, 0, 1, x, y);
    CHECK(near(x, 10) && near(y, 4), "look identity");
    mapLook(10, 4, 0, 0, -1, x, y);
    CHECK(near(x, -10) && near(y, 4), "look flip");
    mapLook(10, 4, 0, 180, 1, x, y);
    CHECK(near(x, -10) && near(y, -4), "look hang negates both axes");
    mapLook(10, 4, 0, 180, -1, x, y);
    CHECK(near(x, 10) && near(y, -4), "look hang then flip");
    mapLook(10, 4, 90, 0, 1, x, y);
    CHECK(near(x, 4) && near(y, -10), "look 90");

    float odx = 0, ody = 0;
    originDelta(true, 5, 16, odx, ody);
    CHECK(near(odx, 5) && near(ody, 16), "y-down origin delta");
    originDelta(false, 5, 16, odx, ody);
    CHECK(near(odx, 5) && near(ody, -16), "y-up origin delta");

    // Canvas top-left (0, -420) in y-down matches a macOS physics frame whose top is y=420.
    float sx = 0, sy = 0;
    canvasToScreen(184, 124, false, 0, 100, -420, 1, true, sx, sy);
    CHECK(near(sx, 284) && near(sy, -296), "y-down head screen");

    if (failures) {
        std::printf("%d edge-peek checks failed\n", failures);
        return 1;
    }
    std::printf("edge-peek checks passed\n");
    return 0;
}
