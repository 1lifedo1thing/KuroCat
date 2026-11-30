// Trackpad component render check: draws the pad in every interaction state without launching the app.
// Compile like scripts/check-skins.sh does (renderer copied with CatSettings → RenderSettings, CatPhysics
// copied without `private(set) `), then run:  check <outputDir> [<cat.kurocat> <keyboard.kurokb>]
import AppKit
import CoreGraphics

final class RenderSettings {
    static let shared = RenderSettings()
    var coatTheme = CatCoatTheme.classicBlack
    var eyeTheme = EyeColorTheme.neonChartreuse
    var keyboardTheme = KeyboardTheme.classicMilk
    var keyboardSkin: KeyboardSkinSpec?
    var activeKeyboardSkin: KeyboardSkinSpec { keyboardSkin ?? KeyboardSkinSpec.builtIn(keyboardTheme) }
    var showKeyLegends = false
    var overrideSkin: SkinSpec?
    var activeSkin: SkinSpec { overrideSkin ?? SkinSpec.builtIn(coatTheme) }
    let showKeyBadges = false
    let keyboardMarquee = false
    var showsKeyboardMarquee: Bool { keyboardMarquee && obsCaptureMode != 2 }
    let obsCaptureMode = 0
    let flipHorizontal = false
    let rotationDeg: CGFloat = 0
    let whiteOutline = true
    let overrideSkinIris = false
    let isEditMode = false
    let isEnglish = false
    let scale: CGFloat = 1.0
}

let arguments = CommandLine.arguments
let output = URL(fileURLWithPath: arguments[1])
try! FileManager.default.createDirectory(at: output, withIntermediateDirectories: true)
if arguments.count > 2, let data = try? Data(contentsOf: URL(fileURLWithPath: arguments[2])) {
    RenderSettings.shared.overrideSkin = try? SkinSpec.parse(data)
}
if arguments.count > 3, let data = try? Data(contentsOf: URL(fileURLWithPath: arguments[3])) {
    RenderSettings.shared.keyboardSkin = try? KeyboardSkinSpec.parse(data)
}

/// Left paw resting on the pointer device, right paw typing — the everyday desk pose.
func pose(_ trackpad: Bool) -> CatPhysics {
    let p = CatPhysics()
    p.isTrackpadActive = trackpad
    p.leftPaw.x.value = 80; p.leftPaw.y.value = 255; p.leftPawOnMouse = true
    p.rightPaw.x.value = 240; p.rightPaw.y.value = 268; p.rightPawTyping = true
    return p
}

func render(_ p: CatPhysics) -> CGContext {
    let ctx = CGContext(data: nil, width: 720, height: 640, bitsPerComponent: 8, bytesPerRow: 720 * 4,
                        space: CGColorSpaceCreateDeviceRGB(), bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
    ctx.translateBy(x: 0, y: 640); ctx.scaleBy(x: 2, y: -2)
    CurrentRenderer.draw(in: ctx, physics: p, showPermissionPill: false)
    return ctx
}

func pixels(_ c: CGContext) -> [UInt8] {
    Array(UnsafeBufferPointer(start: c.data!.assumingMemoryBound(to: UInt8.self), count: 720 * 640 * 4))
}
func save(_ c: CGContext, _ name: String) {
    let rep = NSBitmapImageRep(cgImage: c.makeImage()!)
    try! rep.representation(using: .png, properties: [:])!.write(to: output.appendingPathComponent(name))
}

/// Count of differing pixels inside a canvas rect (logical 360×320 coordinates).
func changedPixels(_ a: [UInt8], _ b: [UInt8], in rect: CGRect) -> Int {
    var count = 0
    for y in Int(rect.minY) * 2..<Int(rect.maxY) * 2 {
        for x in Int(rect.minX) * 2..<Int(rect.maxX) * 2 {
            let i = (y * 720 + x) * 4
            if a[i] != b[i] || a[i + 1] != b[i + 1] || a[i + 2] != b[i + 2] || a[i + 3] != b[i + 3] { count += 1 }
        }
    }
    return count
}

// The pad covers roughly x 13…96, y 236…293 on the canvas.
let padRect = CGRect(x: 10, y: 233, width: 90, height: 64)
var frames: [String: [UInt8]] = [:]

var p = pose(true)
frames["idle"] = pixels(render(p)); save(render(p), "trackpad-idle.png")

p = pose(true); p.mousePressLeft.value = 1
frames["click-left"] = pixels(render(p)); save(render(p), "trackpad-click-left.png")
p = pose(true); p.mousePressRight.value = 1
frames["click-right"] = pixels(render(p)); save(render(p), "trackpad-click-right.png")

p = pose(true); p.trackpadScrollEnergy = 1; p.trackpadScrollVec = CGVector(dx: 0, dy: 3); p.trackpadScrollPhase = 0.33
frames["scroll-down"] = pixels(render(p)); save(render(p), "trackpad-scroll-down.png")
p = pose(true); p.trackpadScrollEnergy = 1; p.trackpadScrollVec = CGVector(dx: 0, dy: -3); p.trackpadScrollPhase = 0.66
save(render(p), "trackpad-scroll-up.png")
p = pose(true); p.trackpadScrollEnergy = 1; p.trackpadScrollVec = CGVector(dx: 3, dy: 0); p.trackpadScrollPhase = 0.15
frames["scroll-right"] = pixels(render(p)); save(render(p), "trackpad-scroll-right.png")

// Scruff carry: the left paw brings the pad along with the keyboard.
p = pose(true); p.scruffDrag.value = 1; p.scruffSwing.value = 0.25
frames["lift"] = pixels(render(p)); save(render(p), "trackpad-lift.png")

p = pose(false)
frames["mouse"] = pixels(render(p)); save(render(p), "mouse-reference.png")

func opaque(_ px: [UInt8]) -> Int { px.filter { $0 != 0 }.count }
precondition(opaque(frames["idle"]!) > 10000, "Empty trackpad render")
precondition(changedPixels(frames["idle"]!, frames["mouse"]!, in: padRect) > 400, "Trackpad did not replace the mouse")
precondition(changedPixels(frames["idle"]!, frames["click-left"]!, in: padRect) > 400, "Left click shows no highlight")
precondition(changedPixels(frames["idle"]!, frames["click-right"]!, in: padRect) > 400, "Right click shows no highlight")
precondition(changedPixels(frames["idle"]!, frames["scroll-down"]!, in: padRect) > 300, "Scroll shows no streak")
precondition(changedPixels(frames["idle"]!, frames["scroll-right"]!, in: padRect) > 300, "Horizontal scroll shows no streak")
precondition(changedPixels(frames["idle"]!, frames["lift"]!, in: CGRect(x: 0, y: 0, width: 360, height: 320)) > 20000, "Lift pose did not change")
print("PASS: trackpad renders in idle / click / scroll / lift states and replaces the mouse; wrote 9 frames to \(output.path)")
