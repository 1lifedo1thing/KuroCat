import Foundation
import CoreGraphics
import AppKit

// MARK: - UI Language

/// UI language. Raw values are persisted in UserDefaults ("KuroCat.Language").
enum AppLanguage: String, CaseIterable {
    case zh, en, ru
}

/// Returns the UI string for the current language. Proper nouns (KuroCat, OBS) stay as-is.
func L(_ zh: String, _ en: String, _ ru: String) -> String {
    switch CatSettings.shared.appLanguage {
    case .zh: return zh
    case .en: return en
    case .ru: return ru
    }
}

// MARK: - Themes & Settings

extension KeyboardTheme {
    var localizedName: String {
        switch self {
        case .classicMilk: return L(rawValue, "Classic Milk White", "Классическая молочно-белая")
        case .midnightHacker: return L(rawValue, "Midnight Hacker Black", "Чёрная «Полночный хакер»")
        case .retroCream: return L(rawValue, "Retro Cream Gray", "Ретро кремово-серая")
        }
    }
}

extension CatCoatTheme {
    var localizedName: String {
        switch self {
        case .classicBlack: return L(rawValue, "Classic Black Cat", "Классический чёрный кот")
        case .siamese: return L(rawValue, "Siamese Cat", "Сиамский кот")
        case .shorthair: return L(rawValue, "Silver Tabby Shorthair", "Серебристый табби с белым")
        case .orangeWhite: return L(rawValue, "Orange & White Cat", "Рыже-белый кот")
        }
    }
}

extension EyeColorTheme {
    var localizedName: String {
        switch self {
        case .neonChartreuse: return L(rawValue, "Neon Chartreuse", "Неоновый шартрёз")
        case .siameseBlue: return L(rawValue, "Siamese Ice Blue", "Сиамский ледяной голубой")
        case .warmAmber: return L(rawValue, "Warm Amber", "Тёплый янтарь")
        case .iceCyan: return L(rawValue, "Ice Cyan", "Ледяной циан")
        case .softAmber: return L(rawValue, "Soft Amber", "Мягкий янтарь")
        case .referenceHazel: return L(rawValue, "Golden Hazel", "Золотисто-ореховый")
        }
    }
}

enum KeyboardTheme: String, CaseIterable {
    case classicMilk = "经典奶白暖黄 (原版)"
    case midnightHacker = "暗夜极客黑"
    case retroCream = "复古奶油灰"
}

/// How the keyboard RGB backlight travels across the deck.
enum KeyboardMarqueeMode: Int, CaseIterable {
    /// Cycle through every mode automatically (default).
    case all = 3
    /// Single band sweeping left → right, then restarting at the left edge (original behaviour).
    case sweep = 0
    /// Seamless circular wrap: the trail leaving the right edge re-enters from the left.
    case loop = 1
    /// A ring expanding outward from the deck centre towards both edges.
    case ripple = 2

    /// Modes used by the `.all` auto-rotation (order matters for the cycle).
    static let rotation: [KeyboardMarqueeMode] = [.sweep, .loop, .ripple]
}

enum CatCoatTheme: String, CaseIterable {
    case classicBlack = "经典小黑猫 (原版)"
    case siamese = "挖煤暹罗猫"
    case shorthair = "美短（银虎斑加白）"
    case orangeWhite = "橘白猫"
}

enum EyeColorTheme: String, CaseIterable {
    case neonChartreuse = "经典荧光黄绿 (原版)"
    case siameseBlue = "暹罗宝石蓝 (暹罗标配)"
    case warmAmber = "琥珀金瞳"
    case iceCyan = "冰晶浅蓝"
    case softAmber = "柔和琥珀"
    case referenceHazel = "淡金青绿"

    static func saved(_ raw: String) -> Self {
        raw == "淡金青绿（参考图）" ? .referenceHazel : (Self(rawValue: raw) ?? .neonChartreuse)
    }

    var primaryColor: NSColor {
        switch self {
        case .neonChartreuse: return NSColor(calibratedRed: 0.79, green: 0.95, blue: 0.25, alpha: 1.0) // #C9F240
        case .siameseBlue:    return NSColor(calibratedRed: 0.69, green: 0.855, blue: 0.95, alpha: 1.0) // #B0DAF2 通透浅淡冰蓝
        case .warmAmber:      return NSColor(calibratedRed: 0.98, green: 0.76, blue: 0.22, alpha: 1.0)
        case .iceCyan:        return NSColor(calibratedRed: 0.45, green: 0.92, blue: 0.96, alpha: 1.0)
        case .referenceHazel: return NSColor(calibratedRed: 218.0/255, green: 178.0/255, blue: 87.0/255, alpha: 1)
        case .softAmber: return NSColor(calibratedRed: 217.0/255, green: 173.0/255, blue: 85.0/255, alpha: 1)
        }
    }

    var glowColor: NSColor {
        switch self {
        case .neonChartreuse: return NSColor(calibratedRed: 0.77, green: 0.95, blue: 0.24, alpha: 0.85)
        case .siameseBlue:    return NSColor(calibratedRed: 0.68, green: 0.85, blue: 0.95, alpha: 0.80)
        case .warmAmber:      return NSColor(calibratedRed: 0.98, green: 0.74, blue: 0.20, alpha: 0.85)
        case .iceCyan:        return NSColor(calibratedRed: 0.42, green: 0.90, blue: 0.98, alpha: 0.85)
        case .referenceHazel: return NSColor(calibratedRed: 218.0/255, green: 178.0/255, blue: 87.0/255, alpha: 0.85)
        case .softAmber: return NSColor(calibratedRed: 217.0/255, green: 173.0/255, blue: 85.0/255, alpha: 0.85)
        }
    }
}

final class CatSettings {
    static let shared = CatSettings()

    var gamepadMode: Int {
        get { min(4,max(0,UserDefaults.standard.integer(forKey: "KuroCat.GamepadMode"))) }
        set { UserDefaults.standard.set(newValue,forKey: "KuroCat.GamepadMode") }
    }
    var gamepadDefault: Int {
        UserDefaults.standard.integer(forKey: "KuroCat.GamepadDefault")
    }
    var gamepadLayouts: [String: Int] {
        UserDefaults.standard.dictionary(forKey: "KuroCat.GamepadLayouts") as? [String: Int] ?? [:]
    }
    func confirmGamepad(_ id: String, layout: Int) {
        guard (1...3).contains(layout) else { return }
        var layouts = gamepadLayouts
        layouts[id] = layout
        UserDefaults.standard.set(layouts,forKey: "KuroCat.GamepadLayouts")
        UserDefaults.standard.set(layout,forKey: "KuroCat.GamepadDefault")
    }

    var showKeyBadges: Bool {
        didSet { UserDefaults.standard.set(showKeyBadges, forKey: "KuroCat.ShowKeyBadges") }
    }
    var showMouseBadges: Bool {
        didSet { UserDefaults.standard.set(showMouseBadges, forKey: "KuroCat.ShowMouseBadges") }
    }
    var showKeyLegends: Bool {
        didSet { UserDefaults.standard.set(showKeyLegends, forKey: "KuroCat.ShowKeyLegends") }
    }
    var footEasterEgg: Bool {
        didSet { UserDefaults.standard.set(footEasterEgg, forKey: "KuroCat.FootEasterEgg") }
    }
    var tailEasterEgg: Bool {
        didSet { UserDefaults.standard.set(tailEasterEgg, forKey: "KuroCat.TailEasterEgg") }
    }
    var keyboardMarquee: Bool {
        didSet { UserDefaults.standard.set(keyboardMarquee, forKey: "KuroCat.KeyboardMarquee") }
    }
    var marqueeMode: KeyboardMarqueeMode {
        didSet { UserDefaults.standard.set(marqueeMode.rawValue, forKey: "KuroCat.MarqueeMode") }
    }
    /// Optional mechanical keyboard sound: 0 = off, 1 = linear, 2 = tactile, 3 = clicky.
    var keySoundProfile: Int {
        didSet { UserDefaults.standard.set(keySoundProfile, forKey: "KuroCat.KeySoundProfile") }
    }
    /// Keyboard sound volume, 0...100.
    var keySoundVolume: Int {
        didSet { UserDefaults.standard.set(keySoundVolume, forKey: "KuroCat.KeySoundVolume") }
    }
    /// Cozy cat purring sound: 0 = off, 1 = pet/sleep (default), 2 = always ambient white noise (stops on anger/dizzy).
    var purrMode: Int {
        didSet { UserDefaults.standard.set(purrMode, forKey: "KuroCat.PurrMode") }
    }
    /// Cat purr volume, 0...100.
    var purrVolume: Int {
        didSet { UserDefaults.standard.set(purrVolume, forKey: "KuroCat.PurrVolume") }
    }
    /// 换肤时的动画：新猫从左侧滑入 → 两只猫顶头 → 旧猫从右侧滑出
    var skinSwapAnimation: Bool {
        didSet { UserDefaults.standard.set(skinSwapAnimation, forKey: "KuroCat.SkinSwapAnimation") }
    }
    var levelKeyboard: Bool {
        didSet {
            UserDefaults.standard.set(levelKeyboard, forKey: "KuroCat.LevelKeyboard")
            KeyboardLayout.levelKeyboard = levelKeyboard
        }
    }
    /// 0 = normal desktop overlay, 1 = OBS transparent window capture, 2 = OBS green screen (#00FF00)
    var obsCaptureMode: Int {
        didSet { UserDefaults.standard.set(obsCaptureMode, forKey: "KuroCat.OBSCaptureMode") }
    }
    /// When true in OBS mode, hide cat behind desktop/offscreen while OBS still captures live frames
    var obsHideDesktop: Bool {
        didSet { UserDefaults.standard.set(obsHideDesktop, forKey: "KuroCat.OBSHideDesktop") }
    }
    /// Automatically hide the pet when another app enters fullscreen
    var autoHideFullscreen: Bool {
        didSet { UserDefaults.standard.set(autoHideFullscreen, forKey: "KuroCat.AutoHideFullscreen") }
    }
    /// Automatically put on headphones with gentle rhythm & music notes when audio/video/music is playing
    var autoHeadphonesOnMusic: Bool {
        didSet { UserDefaults.standard.set(autoHeadphonesOnMusic, forKey: "KuroCat.AutoHeadphonesOnMusic") }
    }
    /// When true, automatic startup update checks stay silent (user clicked "暂不更新"); manual check still works
    var suppressAutoUpdatePrompt: Bool {
        didSet { UserDefaults.standard.set(suppressAutoUpdatePrompt, forKey: "KuroCat.SuppressAutoUpdatePrompt") }
    }
    /// Last app version whose What's New / changelog dialog has been shown to the user
    var lastSeenChangelogVersion: String {
        didSet { UserDefaults.standard.set(lastSeenChangelogVersion, forKey: "KuroCat.LastSeenChangelogVersion") }
    }
    /// 0 = Auto-detect graphics tablet/stylus, 1 = Always show tablet, 2 = Always show mouse
    var tabletMode: Int {
        didSet { UserDefaults.standard.set(tabletMode, forKey: "KuroCat.TabletMode") }
    }
    /// 0 = Auto (trackpad when a trackpad is present and no mouse is), 1 = Always show trackpad, 2 = Always show mouse
    var trackpadMode: Int {
        didSet { UserDefaults.standard.set(trackpadMode, forKey: "KuroCat.TrackpadMode") }
    }
    var flipHorizontal: Bool {
        didSet { UserDefaults.standard.set(flipHorizontal, forKey: "KuroCat.FlipHorizontal") }
    }
    /// Rotation angle in degrees [-180, 180], persisted across restarts
    var rotationDeg: CGFloat {
        didSet { UserDefaults.standard.set(Double(rotationDeg), forKey: "KuroCat.RotationDeg") }
    }
    /// Sticker-style crisp white outer outline around the cat (optional in Settings)
    var whiteOutline: Bool {
        didSet { UserDefaults.standard.set(whiteOutline, forKey: "KuroCat.WhiteOutline") }
    }
    /// Fast-typing angry expression toggle (optional in Settings)
    var enableAnger: Bool {
        didSet { UserDefaults.standard.set(enableAnger, forKey: "KuroCat.EnableAnger") }
    }
    /// Scruff-lifted drag animation toggle (optional in Settings; when off, dragging keeps seated pose)
    var enableDragAnimation: Bool {
        didSet { UserDefaults.standard.set(enableDragAnimation, forKey: "KuroCat.EnableDragAnimation") }
    }
    /// "zh", "en" or "ru" (see AppLanguage)
    var language: String {
        didSet { UserDefaults.standard.set(language, forKey: "KuroCat.Language") }
    }
    var appLanguage: AppLanguage { AppLanguage(rawValue: language) ?? .zh }
    var isEnglish: Bool { appLanguage == .en }
    var alwaysHunt: Bool {
        didSet { UserDefaults.standard.set(alwaysHunt, forKey: "KuroCat.AlwaysHunt") }
    }
    /// Dragging onto a screen edge leaves only the head visible. Default on.
    var edgePeek: Bool {
        didSet { UserDefaults.standard.set(edgePeek, forKey: "KuroCat.EdgePeek") }
    }
    var showsKeyboardMarquee: Bool { keyboardMarquee && obsCaptureMode != 2 }

    /// Runtime-only interactive resize & flip bounding box (toggled via double-click or menu)
    var isEditMode: Bool = false
    var petInteraction: Bool {
        didSet { UserDefaults.standard.set(petInteraction, forKey: "KuroCat.PetInteraction") }
    }
    var fullClickThrough: Bool {
        didSet { UserDefaults.standard.set(fullClickThrough, forKey: "KuroCat.FullClickThrough") }
    }
    var fullScreenOverlay: Bool {
        didSet { UserDefaults.standard.set(fullScreenOverlay, forKey: "KuroCat.FullScreenOverlay") }
    }
    /// Show a toast pill above the cat's head at every whole hour (HH:00)
    var hourlyAnnouncement: Bool {
        didSet { UserDefaults.standard.set(hourlyAnnouncement, forKey: "KuroCat.HourlyAnnouncement") }
    }
    var scale: CGFloat {
        didSet { UserDefaults.standard.set(Double(scale), forKey: "KuroCat.Scale") }
    }
    var coatTheme: CatCoatTheme {
        didSet { UserDefaults.standard.set(coatTheme.rawValue, forKey: "KuroCat.CoatTheme") }
    }
    var keyboardTheme: KeyboardTheme {
        didSet { UserDefaults.standard.set(keyboardTheme.rawValue, forKey: "KuroCat.KeyboardTheme") }
    }
    var eyeTheme: EyeColorTheme {
        didSet { UserDefaults.standard.set(eyeTheme.rawValue, forKey: "KuroCat.EyeTheme") }
    }
    /// True once the user explicitly picks an eye colour, allowing desktop settings to override a skin's built-in iris.
    var overrideSkinIris: Bool {
        didSet { UserDefaults.standard.set(overrideSkinIris, forKey: "KuroCat.OverrideSkinIris") }
    }
    /// Content id of the imported .kurocat skin in use; empty = the built-in coatTheme.
    var customSkin: String {
        didSet { UserDefaults.standard.set(customSkin, forKey: "KuroCat.CustomSkin") }
    }
    private var cachedSkinKey: String = ""
    private var cachedSkinRev: Int = -1
    private var cachedSkinValue: SkinSpec?
    private var cachedKBKey: String = ""
    private var cachedKBRev: Int = -1
    private var cachedKBValue: KeyboardSkinSpec?

    /// The skin the renderer draws: the imported one while its file still exists, else the built-in coat.
    var activeSkin: SkinSpec {
        let lib = SkinLibrary.shared
        let key = customSkin.isEmpty ? "coat:\(coatTheme.rawValue)" : "custom:\(customSkin)"
        if key == cachedSkinKey && lib.revision == cachedSkinRev, let cached = cachedSkinValue {
            return cached
        }
        let resolved = lib.skin(id: customSkin) ?? SkinSpec.builtIn(coatTheme)
        cachedSkinKey = key
        cachedSkinRev = lib.revision
        cachedSkinValue = resolved
        return resolved
    }
    /// Content id of the imported .kurokb / keyboard.json skin in use; empty = the built-in keyboardTheme.
    var customKeyboard: String {
        didSet { UserDefaults.standard.set(customKeyboard, forKey: "KuroCat.CustomKeyboard") }
    }
    /// User-chosen skins directory path; empty = default Application Support/KuroCat/skins.
    var customSkinsDirectory: String {
        didSet { UserDefaults.standard.set(customSkinsDirectory, forKey: SkinLibrary.customDirectoryKey) }
    }
    /// The keyboard/mouse skin the renderer draws: the imported one while its file still exists, else built-in.
    var activeKeyboardSkin: KeyboardSkinSpec {
        let lib = KeyboardSkinLibrary.shared
        let key = customKeyboard.isEmpty ? "kb:\(keyboardTheme.rawValue)" : "custom:\(customKeyboard)"
        if key == cachedKBKey && lib.revision == cachedKBRev, let cached = cachedKBValue {
            return cached
        }
        let resolved = lib.skin(id: customKeyboard) ?? KeyboardSkinSpec.builtIn(keyboardTheme)
        cachedKBKey = key
        cachedKBRev = lib.revision
        cachedKBValue = resolved
        return resolved
    }

    private init() {
        let d = UserDefaults.standard
        showKeyBadges = d.object(forKey: "KuroCat.ShowKeyBadges") as? Bool ?? true
        showMouseBadges = d.object(forKey: "KuroCat.ShowMouseBadges") as? Bool ?? true
        showKeyLegends = d.object(forKey: "KuroCat.ShowKeyLegends") as? Bool ?? true
        footEasterEgg = d.object(forKey: "KuroCat.FootEasterEgg") as? Bool ?? true
        tailEasterEgg = d.object(forKey: "KuroCat.TailEasterEgg") as? Bool ?? true
        keyboardMarquee = d.object(forKey: "KuroCat.KeyboardMarquee") as? Bool ?? true
        marqueeMode = KeyboardMarqueeMode(rawValue: d.object(forKey: "KuroCat.MarqueeMode") as? Int ?? 3) ?? .all
        keySoundProfile = max(0, min(4, d.object(forKey: "KuroCat.KeySoundProfile") as? Int ?? 0))
        keySoundVolume = max(0, min(100, d.object(forKey: "KuroCat.KeySoundVolume") as? Int ?? 60))
        purrMode = max(0, min(2, d.object(forKey: "KuroCat.PurrMode") as? Int ?? 1))
        purrVolume = max(0, min(100, d.object(forKey: "KuroCat.PurrVolume") as? Int ?? 55))
        skinSwapAnimation = d.object(forKey: "KuroCat.SkinSwapAnimation") as? Bool ?? true
        levelKeyboard = d.object(forKey: "KuroCat.LevelKeyboard") as? Bool ?? true
        KeyboardLayout.levelKeyboard = levelKeyboard
        obsCaptureMode = d.object(forKey: "KuroCat.OBSCaptureMode") as? Int ?? 0
        obsHideDesktop = d.object(forKey: "KuroCat.OBSHideDesktop") as? Bool ?? false
        autoHideFullscreen = d.object(forKey: "KuroCat.AutoHideFullscreen") as? Bool ?? false
        autoHeadphonesOnMusic = d.object(forKey: "KuroCat.AutoHeadphonesOnMusic") as? Bool ?? true
        suppressAutoUpdatePrompt = d.object(forKey: "KuroCat.SuppressAutoUpdatePrompt") as? Bool ?? false
        lastSeenChangelogVersion = d.string(forKey: "KuroCat.LastSeenChangelogVersion") ?? ""
        tabletMode = d.object(forKey: "KuroCat.TabletMode") as? Int ?? 0
        trackpadMode = d.object(forKey: "KuroCat.TrackpadMode") as? Int ?? 0
        flipHorizontal = d.object(forKey: "KuroCat.FlipHorizontal") as? Bool ?? false
        rotationDeg = CGFloat(d.object(forKey: "KuroCat.RotationDeg") as? Double ?? 0.0)
        whiteOutline = d.object(forKey: "KuroCat.WhiteOutline") as? Bool ?? true
        enableAnger = d.object(forKey: "KuroCat.EnableAnger") as? Bool ?? true
        enableDragAnimation = d.object(forKey: "KuroCat.EnableDragAnimation") as? Bool ?? true
        language = d.string(forKey: "KuroCat.Language") ?? "zh"
        petInteraction = d.object(forKey: "KuroCat.PetInteraction") as? Bool ?? true
        alwaysHunt = d.bool(forKey: "KuroCat.AlwaysHunt")
        edgePeek = d.object(forKey: "KuroCat.EdgePeek") as? Bool ?? true
        fullClickThrough = d.object(forKey: "KuroCat.FullClickThrough") as? Bool ?? false
        fullScreenOverlay = d.object(forKey: "KuroCat.FullScreenOverlay") as? Bool ?? true
        hourlyAnnouncement = d.object(forKey: "KuroCat.HourlyAnnouncement") as? Bool ?? true
        let savedScale = d.double(forKey: "KuroCat.Scale")
        scale = savedScale > 0.3 ? CGFloat(savedScale) : 1.0
        coatTheme = CatCoatTheme(rawValue: d.string(forKey: "KuroCat.CoatTheme") ?? "") ?? .classicBlack
        keyboardTheme = KeyboardTheme(rawValue: d.string(forKey: "KuroCat.KeyboardTheme") ?? "") ?? .classicMilk
        let savedEye = d.string(forKey: "KuroCat.EyeTheme") ?? ""
        eyeTheme = EyeColorTheme.saved(savedEye)
        overrideSkinIris = d.object(forKey: "KuroCat.OverrideSkinIris") as? Bool ?? false
        customSkin = d.string(forKey: "KuroCat.CustomSkin") ?? ""
        customKeyboard = d.string(forKey: "KuroCat.CustomKeyboard") ?? ""
        customSkinsDirectory = d.string(forKey: SkinLibrary.customDirectoryKey) ?? ""
    }
}

// MARK: - Spring Primitives

struct Spring1D {
    var value: CGFloat
    var velocity: CGFloat = 0
    var target: CGFloat

    init(_ initial: CGFloat) {
        self.value = initial
        self.target = initial
    }

    mutating func step(dt: CGFloat, stiffness: CGFloat = 260, damping: CGFloat = 22) {
        if value == target && velocity == 0 { return }
        let force = (target - value) * stiffness
        let damp = velocity * damping
        velocity += (force - damp) * dt
        value += velocity * dt
        if abs(target - value) < 1e-5 && abs(velocity) < 1e-4 {
            value = target
            velocity = 0
        }
    }
}

struct Spring2D {
    var x: Spring1D
    var y: Spring1D

    init(_ pt: CGPoint) {
        self.x = Spring1D(pt.x)
        self.y = Spring1D(pt.y)
    }

    var point: CGPoint { CGPoint(x: x.value, y: y.value) }
    var target: CGPoint {
        get { CGPoint(x: x.target, y: y.target) }
        set { x.target = newValue.x; y.target = newValue.y }
    }

    mutating func step(dt: CGFloat, stiffness: CGFloat = 340, damping: CGFloat = 25) {
        x.step(dt: dt, stiffness: stiffness, damping: damping)
        y.step(dt: dt, stiffness: stiffness, damping: damping)
    }
}

// MARK: - Particles

struct FloatingKeycap {
    let id: Int
    let label: String
    var position: CGPoint
    var velocity: CGPoint
    var age: CGFloat = 0
    let lifetime: CGFloat = 1.25
    var rotation: CGFloat
}

struct PurrSparkle {
    var position: CGPoint
    var velocity: CGPoint
    var age: CGFloat = 0
    let lifetime: CGFloat = 0.9
    let isSleepZ: Bool
}

struct ScriptedFrameInput {
    var now: CFTimeInterval
    var activeKeys: Set<PhysicalKey>
    var orderedKeys: [PhysicalKey]
    var mouseScreenPos: CGPoint
    var mouseVelocity: CGVector
    var leftMouseDown: Bool
    var rightMouseDown: Bool
    var otherMouseDown: Bool = false
    var lastMouseMoveTime: CFTimeInterval
    var lastMouseClickTime: CFTimeInterval
    var lastKeyActivityTime: CFTimeInterval
}

// MARK: - Cat Physics & Procedural Animation State

struct GamepadInput {
    var keys: UInt32 = 0
    var x: CGFloat = 0
    var y: CGFloat = 0
    var lt: CGFloat = 0
    var rt: CGFloat = 0
}

struct GamepadPose {
    static let labels = [
        ["A","B","X","Y","LB","RB","LT","RT","LS","RS","View","Menu","▲","▼","◄","►"],
        ["✕","○","□","△","L1","R1","L2","R2","L3","R3","Create","Options","▲","▼","◄","►"],
        ["B","A","Y","X","L","R","ZL","ZR","LS","RS","-","+","▲","▼","◄","►"]
    ]
    static let badgeColors = [
        [0x28724E,0xAA3F4B,0x3F68A2,0x9A6B17],
        [0x4E70AE,0xAD5269,0x8B5D91,0x428679],
        [0x4C4965,0x4C4965,0x4C4965,0x4C4965]
    ]
    static func left(_ key: Int) -> Bool { key == 4 || key == 6 || key == 8 || key == 10 || key >= 12 }
    static func bit(_ key: Int) -> UInt32 { 1 << key }
    var layout = 0
    private(set) var keys: UInt32 = 0
    private(set) var x: CGFloat = 0
    private(set) var y: CGFloat = 0
    private(set) var leftLift: CGFloat = 0
    private(set) var rightLift: CGFloat = 0
    private var recoil: CGFloat = 0
    private var recoilX: CGFloat = 0
    private(set) var badges = Array(repeating: CGFloat(0), count: 16)
    private var order = Array(repeating: 0, count: 16)
    private var nextOrder = 0

    mutating func update(_ input: GamepadInput, layout selected: Int, dt: CGFloat) {
        guard (1...3).contains(selected) else { self = GamepadPose(); return }
        layout = selected
        let dt = max(0, min(0.15, dt))
        func ease(_ from: CGFloat, _ to: CGFloat, _ rate: CGFloat) -> CGFloat {
            from + (to-from)*(1-exp(-dt*rate))
        }
        func deadzone(_ value: CGFloat) -> CGFloat {
            (value < 0 ? -1 : 1) * min(1,max(0,(abs(value)-0.16)/0.84))
        }
        x = ease(x,deadzone(input.x),13)
        y = ease(y,deadzone(input.y),13)
        var pressed = input.keys
        if input.lt >= (keys & Self.bit(6) != 0 ? 0.40 : 0.55) { pressed |= Self.bit(6) }
        if input.rt >= (keys & Self.bit(7) != 0 ? 0.40 : 0.55) { pressed |= Self.bit(7) }
        let edges = pressed & ~keys
        var leftCount = 0
        var count = (pressed & 0xFFF).nonzeroBitCount
        if pressed & 0xF000 != 0 { count += 1; leftCount += 1 }
        for key in 0..<16 {
            let pressedKey = pressed & Self.bit(key) != 0
            if key < 12 && pressedKey && Self.left(key) { leftCount += 1 }
            if edges & Self.bit(key) != 0 {
                nextOrder += 1
                order[key] = nextOrder
                recoil = 1
                recoilX = Self.left(key) ? -1 : 1
            }
            badges[key] = ease(badges[key],pressedKey ? 1 : 0,pressedKey ? 32 : 12)
        }
        keys = pressed
        if edges == 0 { recoil = ease(recoil,0,13) }
        leftLift = ease(leftLift,count >= 2 || leftCount > 0 ? 1 : 0,22)
        rightLift = ease(rightLift,count >= 2 || count > leftCount ? 1 : 0,22)
    }

    func newest(onLeft: Bool) -> [Int] {
        Array((0..<16).filter { Self.left($0) == onLeft && badges[$0] >= 0.035 }
            .sorted {
                let a = keys & Self.bit($0) != 0, b = keys & Self.bit($1) != 0
                return a != b ? a : order[$0] > order[$1]
            }.prefix(2))
    }

    func angle(_ time: CGFloat) -> CGFloat {
        sin(time*2.6)*0.016 + (rightLift-leftLift)*0.075 + x*0.034 + recoilX*recoil*0.043
    }

    func centerY(_ time: CGFloat) -> CGFloat {
        KuroRig.gamepadCenterY+sin(time*3.2)*1.8+y*1.2+recoil*2.1
    }

    var scale: CGFloat { 1+recoil*0.023 }

    func map(_ px: CGFloat, _ py: CGFloat, time: CGFloat, seatX: CGFloat) -> CGPoint {
        let turn = angle(time)
        return CGPoint(x: seatX + (px*cos(turn)-py*sin(turn))*scale,
                       y: centerY(time) + (px*sin(turn)+py*cos(turn))*scale)
    }

    func paw(onLeft: Bool, time: CGFloat, seatX: CGFloat, seatY: CGFloat) -> CGPoint {
        let sign: CGFloat = onLeft ? -1 : 1
        let amount = onLeft ? leftLift : rightLift
        var x = sign*KuroRig.gamepadPawX, y = KuroRig.gamepadPawY
        if let key = newest(onLeft:onLeft).first, keys & Self.bit(key) != 0 {
            if key == 1 || key == 14 { x += sign*KuroRig.gamepadPawStepX }
            if [2,15,10,11].contains(key) { x -= sign*KuroRig.gamepadPawStepX }
            if [0,13,8,9].contains(key) { y += KuroRig.gamepadPawStepY }
            if [3,12,6,7].contains(key) { y -= KuroRig.gamepadPawStepY }
        }
        let target = map(x,y,time:time,seatX:seatX)
        let restX = seatX+sign*KuroRig.gamepadPawRestX, restY = seatY+KuroRig.gamepadPawRestY
        return CGPoint(x: restX+(target.x-restX)*amount,y: restY+(target.y-restY)*amount)
    }
}

final class CatPhysics {
    // Logical canvas dimensions
    static let canvasSize = CGSize(width: 360, height: 320)

    // Rest positions
    static let seatAnchor = CGPoint(x: 184, y: 226)
    static let leftPawRest = CGPoint(x: 164, y: 235)
    static let rightPawRest = CGPoint(x: 204, y: 235)
    static let hindFootRest = CGPoint(x: 214, y: 234)
    static let mouseBaseCenter = CGPoint(x: 78, y: 258)

    // Springs
    var leftPaw = Spring2D(leftPawRest)
    var rightPaw = Spring2D(rightPawRest)
    var hindFoot = Spring2D(hindFootRest)
    var hindFootActive = Spring1D(0) // 0 = tucked, 1 = kicking 3rd key
    var tailTip = Spring2D(CGPoint(x: 275, y: 196))
    var tailTyping = Spring1D(0)
    var tailFlick = Spring2D(.zero)
    var tailCurl = Spring1D(0)
    var tailAgility = Spring1D(0)
    private var tailFlickHold: CGFloat = 0
    private var tailFlickCooldown: CGFloat = 0
    // Keyboard marquee: normalized position (0..1) of the light head, plus its speed boost.
    var marqueePhase: CGFloat = 0
    var marqueeBoost = Spring1D(0)
    /// Elapsed seconds inside the current mode while `.all` auto-rotation is active.
    private var marqueeRotationElapsed: Double = 0
    /// Seconds each marquee mode stays on screen before the next one takes over.
    private let marqueeRotationPeriod: Double = 10
    private(set) var marqueeRotationIndex: Int = 0

    /// The mode actually rendered this frame: the user's pick, or the rotating one when `.all`.
    var effectiveMarqueeMode: KeyboardMarqueeMode {
        let selected = CatSettings.shared.marqueeMode
        guard selected == .all else { return selected }
        let rotation = KeyboardMarqueeMode.rotation
        return rotation[marqueeRotationIndex % rotation.count]
    }

    // MARK: - 换肤过渡动画

    enum SkinSwapPhase { case incoming, bump, outgoing }

    /// 一次换肤过渡的进行状态；旧皮肤快照保存在结构里，方便同帧画两只猫。
    struct SkinSwapState {
        var phase: SkinSwapPhase = .incoming
        var elapsed: CGFloat = 0
        var fromSkin: SkinSpec
    }

    /// 三段时长：新猫滑入 / 顶头 / 旧猫滑出，合计约 2 秒。
    static let skinSwapIncomingDuration: CGFloat = 0.90
    static let skinSwapBumpDuration: CGFloat = 0.50
    static let skinSwapOutgoingDuration: CGFloat = 0.60
    static let skinSwapTotalDuration = skinSwapIncomingDuration + skinSwapBumpDuration + skinSwapOutgoingDuration

    private(set) var skinSwap: SkinSwapState?
    var isSkinSwapping: Bool { skinSwap != nil }
    /// 上一帧使用的皮肤，用来侦测换肤并保留旧外观。
    private var lastRenderSkin: SkinSpec?

    /// 推进或启动换肤过渡：皮肤 id 变化时记录旧皮肤，动画走完后自动回到 idle。
    private func updateSkinSwap(_ skin: SkinSpec, dt: CGFloat) {
        if var swap = skinSwap {
            swap.elapsed += dt
            if swap.elapsed >= Self.skinSwapTotalDuration {
                skinSwap = nil
            } else {
                let bumpEnd = Self.skinSwapIncomingDuration + Self.skinSwapBumpDuration
                swap.phase = swap.elapsed < Self.skinSwapIncomingDuration
                    ? .incoming
                    : (swap.elapsed < bumpEnd ? .bump : .outgoing)
                skinSwap = swap
            }
        }
        defer { lastRenderSkin = skin }
        guard CatSettings.shared.skinSwapAnimation,
              let previous = lastRenderSkin, previous.id != skin.id,
              previous.renderStyle.supportsSkinSwap, skin.renderStyle.supportsSkinSwap
        else { return }
        skinSwap = SkinSwapState(phase: .incoming, elapsed: 0, fromSkin: previous)
    }

    var bodyShiftX = Spring1D(0)
    var bodyTilt = Spring1D(0)       // radians
    var bodySquash = Spring1D(1.0)
    var headTilt = Spring1D(0)       // radians (roll)
    var headYaw = Spring1D(0)        // -1 (turn left) ... +1 (turn right)
    var headPitch = Spring1D(0)      // -1 (look up)   ... +1 (look down)
    var headOffsetY = Spring1D(0)
    var earFold = Spring1D(0)        // 0 = alert, 1 = relaxed petting ears
    var earTwitch = Spring1D(0)

    var eyeGaze = Spring2D(.zero)    // normalized [-1..1, -1..1]
    var pupilScale = Spring1D(1.0)
    var huntIntensity = Spring1D(0)  // 0 = normal slit pupils, 1 = full hunting crouch + big round boba pupils!
    var scruffDrag = Spring1D(0)      // 0 = seated, 1 = picked up by neck scruff
    /// 0 = full cat, 1 = clipped to the head at a screen edge. `edgePeekHang` is degrees, 180 on the top edge.
    var edgePeek = Spring1D(0)
    var edgePeekHang = Spring1D(0)
    var edgePeekPaws = Spring1D(0)
    var edgePeekReveal = Spring1D(0)
    var edgePeekTarget: CGFloat = 0
    var edgePeekHangTarget: CGFloat = 0
    var edgePeekRevealTarget: CGFloat = 0
    /// Work-area edge the cat is parked on (EdgePeek.edge*), 0 when it is not peeking.
    var edgePeekEdge = 0
    /// Canvas-space distance from the head centre to that edge; the renderer masks against it.
    var edgePeekBoundary: CGFloat = 0
    /// Parked window origin without the reveal offset, so leaning out is never mistaken for the
    /// user dragging the cat away from the edge.
    var edgePeekBase = CGPoint.zero
    var edgePeekLast = CGPoint.zero
    /// True after the mouse is released while the head is still on an outer edge.
    var edgePeekHold = false
    var scruffSwing = Spring1D(0)     // horizontal pendulum sway while dragged (+ = trails left when dragged right)
    var scruffSwingY = Spring1D(0)    // vertical inertia while dragged (+ = stretches down when lifted up, - = floats up when dropped)
    var scruffTailSwing = Spring1D(0) // looser secondary tail whip/billow while dragged
    var lieIntensity = Spring1D(0)    // 0 = sitting, 1 = lying cozily on keyboard while idle
    var angerIntensity = Spring1D(0)  // 0 = calm, 1 = angry from very fast typing
    var dizzyIntensity = Spring1D(0)  // 0 = clear, 1 = dizzy spiral eyes + slumped beside keyboard
    /// True while the cat lies down or sits up; a cat lying still (asleep) is not changing.
    var isChangingLie: Bool {
        abs(lieIntensity.target - lieIntensity.value) > 0.02 || abs(lieIntensity.velocity) > 0.02
    }
    private(set) var dizzyPhase: CGFloat = 0
    private(set) var isScruffDragging = false
    private var scruffDragDx: CGFloat = 0
    private var scruffDragDy: CGFloat = 0
    private var scruffDragAccumX: CGFloat = 0
    private var scruffDragAccumY: CGFloat = 0
    // Pickup shaking changes only the face, never the existing collapse state.
    var scruffDizzyIntensity = Spring1D(0)
    private(set) var scruffShakeDuration: CGFloat = 0
    private var scruffShakeDirection = CGVector.zero
    private var scruffShakeLastReversal: CGFloat = -100
    private var scruffDizzyTimer: CGFloat = 0
    private var fastMouseDuration: CGFloat = 0
    private var dizzyTimer: CGFloat = 0
    private var fastTypeAccum: CGFloat = 0
    private var angerBurstTimer: CGFloat = 0
    private var angerCooldown: CGFloat = 0
    var mouseOffset = Spring2D(.zero)
    var mousePressLeft = Spring1D(0)
    var mousePressRight = Spring1D(0)
    var mousePressMiddle = Spring1D(0)

    // Graphics Tablet & Stylus state (auto-activates when a tablet/pen is connected or forced on!)
    static func tabletQuadPoint(u: CGFloat, v: CGFloat) -> CGPoint {
        let tl = CGPoint(x: 18, y: 235), tr = CGPoint(x: 94, y: 240)
        let bl = CGPoint(x: 13, y: 284), br = CGPoint(x: 91, y: 289)
        let topX = tl.x + (tr.x - tl.x) * u
        let topY = tl.y + (tr.y - tl.y) * u
        let botX = bl.x + (br.x - bl.x) * u
        let botY = bl.y + (br.y - bl.y) * u
        return CGPoint(x: topX + (botX - topX) * v, y: topY + (botY - topY) * v)
    }

    struct TabletStrokePoint {
        var point: CGPoint
        var age: CGFloat
    }

    private(set) var isTabletActive = false
    var tabletNib = Spring2D(CGPoint(x: 60, y: 261))
    var tabletPenPress = Spring1D(0)
    var tabletPenTilt = Spring1D(0)
    var tabletTrail: [TabletStrokePoint] = []

    // Trackpad (replaces the mouse while a trackpad is in use; the keyboard stays)
    /// u = 0…1 across the pad, v = 0…1 from its back edge to its front edge. The whole pad is
    /// tilted clockwise so it sits angled the way the mouse did.
    static func trackpadQuadPoint(u: CGFloat, v: CGFloat) -> CGPoint {
        let tl = CGPoint(x: 19, y: 236), tr = CGPoint(x: 96, y: 241)
        let bl = CGPoint(x: 13, y: 283), br = CGPoint(x: 92, y: 289)
        let topX = tl.x + (tr.x - tl.x) * u
        let topY = tl.y + (tr.y - tl.y) * u
        let botX = bl.x + (br.x - bl.x) * u
        let botY = bl.y + (br.y - bl.y) * u
        let p = CGPoint(x: topX + (botX - topX) * v, y: topY + (botY - topY) * v)
        let center = CGPoint(x: (tl.x + tr.x + bl.x + br.x) / 4, y: (tl.y + tr.y + bl.y + br.y) / 4)
        let dx = p.x - center.x, dy = p.y - center.y
        let tilt = 15 * CGFloat.pi / 180
        return CGPoint(x: center.x + dx * cos(tilt) - dy * sin(tilt),
                       y: center.y + dx * sin(tilt) + dy * cos(tilt))
    }
    /// Where a pointer position lands on the glass. Both inputs are 0…1 across the screen, y measured from
    /// the top. The pad is the cat's, seen from across the desk like the keyboard: screen right is the pad's
    /// left and the top of the screen is its near edge.
    static func trackpadTouch(screenX: CGFloat, fromTop: CGFloat) -> CGPoint {
        trackpadQuadPoint(u: 0.88 - screenX * 0.76, v: 0.86 - fromTop * 0.72)
    }
    private(set) var isTrackpadActive = false
    /// Where the pointer is on the glass: the touch point the paw follows.
    var trackpadNib = Spring2D(CGPoint(x: 55, y: 262))
    private(set) var scruffStartedHoldingPen = false
    private(set) var scruffPenStartNib = CGPoint(x: 60, y: 261)
    private(set) var scruffPenStartAngle: CGFloat = -2.45

    // Standard cats share one pen geometry in both the desk and carried poses so paw grips the barrel middle.
    static let stylusBarrelGripDistance: CGFloat = 22.0
    static let stylusGripOffsetX: CGFloat = -5.0
    static let stylusBaseAngle: CGFloat = -2.45
    var stylusAngle: CGFloat { Self.stylusBaseAngle + tabletPenTilt.value }
    var stylusPawGrip: CGPoint {
        let nib = tabletNib.point
        return CGPoint(
            x: nib.x + cos(stylusAngle) * Self.stylusBarrelGripDistance - Self.stylusGripOffsetX,
            y: nib.y + sin(stylusAngle) * Self.stylusBarrelGripDistance
        )
    }

    // Paw mode flags (for crisp outline & posture rendering)
    private(set) var leftPawOnMouse = false
    private(set) var leftPawTyping = false
    private(set) var rightPawTyping = false

    // Keycap glow & press depths
    var keyGlow: [PhysicalKey: CGFloat] = [:]
    var floatingKeycaps: [FloatingKeycap] = []
    var sparkles: [PurrSparkle] = []
    private var nextBadgeID = 1
    private var badgeCascadeIndex = 0
    private var lastBadgeTime: CFTimeInterval = 0

    // Time & blink
    private(set) var time: CGFloat = 0
    private(set) var tailPhase: CGFloat = 0
    private var nextBlinkTime: CGFloat = 3.2
    private(set) var blinkProgress: CGFloat = 0 // 0 = open, 1 = closed
    private(set) var isBlinking = false
    private var blinkTimer: CGFloat = 0

    // Petting state
    private(set) var petHeadIntensity: CGFloat = 0  // 0..1 -> happy closed lime lines
    private(set) var petBodyIntensity: CGFloat = 0  // 0..1 -> blissful half-squint
    private(set) var totalPetSessions: Int = UserDefaults.standard.integer(forKey: "KuroCat.PetCount")
    private var petStrokeAccumulator: CGFloat = 0
    private var lastPetTime: CFTimeInterval = 0
    private var isCurrentlyPetting = false
    private var petCursorCanvasPos: CGPoint = .zero
    private var petSparkleCooldown: CGFloat = 0

    // Sleepy idle state
    private(set) var sleepiness: CGFloat = 0 // 0 = awake, 1 = napping
    var isMusicPlaying: Bool = false
    var gamepad = GamepadPose()
    private var lastGamepadActivity: CFTimeInterval = 0
    private var hadGamepad = false
    var gamepadConnected: Bool { gamepad.layout != 0 }
    var holdsGamepad: Bool {
        !edgePeekHold && gamepadConnected && scruffDrag.value <= 0.005 && lieIntensity.value <= 0.22 && sleepiness < 0.45 && dizzyIntensity.value <= 0.10
    }
    private(set) var musicIntensity: CGFloat = 0 // 0 = no headphones, 1 = wearing headphones & vibing
    private(set) var musicPhase: CGFloat = 0     // continuous beat phase (~112 BPM)
    private(set) var yawnAmount: CGFloat = 0 // 0 = closed, 1 = peak wide yawn before sleep
    private var yawnTimer: CGFloat = 0
    private(set) var isYawning = false
    private var hasYawnedThisIdle = false
    private var sleepZCooldown: CGFloat = 0

    // Recent key memory so fast single taps linger visibly (~140ms)
    private var recentLeftKey: (key: PhysicalKey, time: CFTimeInterval)?
    private var recentRightKey: (key: PhysicalKey, time: CFTimeInterval)?
    private var lastTypedPoint: CGPoint?

    // Video-2 Xiao Douni independent signed slap arm springs (-1 = slammed on key, 0 = ready, +1 = high windup)
    var douniSlapSide: Int = 0
    var douniSlapTimer: CGFloat = 0
    var douniLastLeftKeyTime: CFTimeInterval = -10
    var douniLastRightKeyTime: CFTimeInterval = -10
    var douniLeftRaise = Spring1D(0)
    var douniRightRaise = Spring1D(0)
    var douniLeftKeyTarget = Spring2D(CGPoint(x: 318, y: 422))
    var douniRightKeyTarget = Spring2D(CGPoint(x: 512, y: 462))
    var douniMouseBlend = Spring1D(0)
    var douniLoafBlend = Spring1D(0)
    var scruffHoldTime: CGFloat = 0
    var scruffDropTimer: CGFloat = 0
    // Disney 12-principles tactile keyboard impact recoil, tilt shudder & keycap spark burst
    var kbImpactY = Spring1D(0)
    var kbImpactTilt = Spring1D(0)
    var kbSparkTimer: CGFloat = 0
    var kbSparkKey: PhysicalKey? = nil

    var passwordFieldFocused = false {
        didSet {
            if passwordFieldFocused && !oldValue {
                floatingKeycaps.removeAll()
                keyGlow.removeAll()
                kbSparkTimer = 0
            }
        }
    }

    // Computed eye closure (0 = wide open, 0.55 = half squint, 1 = fully closed)
    var effectiveEyeClosure: CGFloat {
        let petClose = max(petHeadIntensity * 1.0, petBodyIntensity * 0.62)
        let sleepClose = max(sleepiness * 0.92, yawnAmount * 0.96)
        return passwordFieldFocused ? 1 : min(1.0, max(blinkProgress, max(petClose, sleepClose)))
    }

    var breathingOffset: CGFloat { sin(time * 2.1) * 1.6 }

    /// True when eyes should draw the signature glowing lime horizontal closed-eye lines
    var isHappyClosedEyes: Bool {
        passwordFieldFocused || petHeadIntensity > 0.45
    }

    var isBlissfulSquint: Bool {
        petBodyIntensity > 0.35 && !isHappyClosedEyes
    }

    // MARK: - Input Hooks

    func triggerKeyDown(_ key: PhysicalKey, at timestamp: CFTimeInterval? = nil, badgeLabel: String? = nil) {
        let now = timestamp ?? CACurrentMediaTime()
        let vk = key.visualKey
        keyGlow[vk] = 1.0

        let pt = KeyboardLayout.canvasPoint(for: vk)
        lastTypedPoint = pt

        if edgePeekHold {
            // Both paws are gripping the ledge. Any keystroke reaction here would move the head
            // sample (the paw snap nudges bodyShiftX, the bob nudges headOffsetY) and the parked
            // window chases it, which reads as the cat shivering on the edge.
            sleepiness = 0
            return
        }

        // Snap memory to the appropriate paw with lively bounce velocity
        let active = InputEngine.shared.activeKeys
        let leftHeld = active.contains { $0.prefersLeftPaw }
        let rightHeld = active.contains { !$0.prefersLeftPaw }

        if key.prefersLeftPaw {
            recentLeftKey = (vk, now)
            leftPaw.y.velocity -= 180
        } else if !rightHeld || !leftHeld {
            recentRightKey = (vk, now)
            rightPaw.y.velocity -= 180
        } else {
            recentRightKey = (vk, now)
            rightPaw.y.velocity -= 180
        }

        // Expressive micro-reactions
        if CatSettings.shared.activeSkin.typingStyle == .douni {
            let keyPt = KeyboardLayout.v2KeyCellCenter(for: vk)
            let useLeft = vk.prefersLeftPaw
            douniSlapSide = useLeft ? 0 : 1
            douniSlapTimer = 0.28
            douniMouseBlend.target = 0
            if douniMouseBlend.value > 0.05 {
                douniMouseBlend.velocity = min(douniMouseBlend.velocity, -14.0)
            }
            douniLoafBlend.target = 0
            let angerBoost: CGFloat = 1.0 + max(0, min(1, angerIntensity.value)) * 0.35
            if useLeft {
                let chordOther = (now - douniLastRightKeyTime) < 0.035
                douniLastLeftKeyTime = now
                douniLeftKeyTarget.target = keyPt
                // Independent signed spring (-1 = slam on keycap, +1 = flung high):
                // On rapid same-side repeat, visibly pop up (+0.50) then whip down so EVERY keystroke re-slaps cleanly!
                if douniLeftRaise.value < -0.15 {
                    douniLeftRaise.value = 0.50
                    douniLeftRaise.velocity = -15.5 * angerBoost
                } else {
                    douniLeftRaise.velocity = -22.0 * angerBoost
                }
                douniLeftRaise.target = -1.0
                if !chordOther {
                    douniRightRaise.target = 1.02
                    douniRightRaise.velocity = max(douniRightRaise.velocity + 6.0, 17.0 * angerBoost)
                }
                leftPaw.y.velocity += 220
            } else {
                let chordOther = (now - douniLastLeftKeyTime) < 0.035
                douniLastRightKeyTime = now
                douniRightKeyTarget.target = keyPt
                if douniRightRaise.value < -0.15 {
                    douniRightRaise.value = 0.50
                    douniRightRaise.velocity = -15.5 * angerBoost
                } else {
                    douniRightRaise.velocity = -22.0 * angerBoost
                }
                douniRightRaise.target = -1.0
                if !chordOther {
                    douniLeftRaise.target = 1.02
                    douniLeftRaise.velocity = max(douniLeftRaise.velocity + 6.0, 17.0 * angerBoost)
                }
                rightPaw.y.velocity += 220
            }
            // Disney Squash & Stretch + Impact Recoil + Secondary Action on keyboard, cord & ears!
            kbImpactY.velocity += 24.0 * angerBoost
            kbImpactTilt.velocity += (useLeft ? -10.5 : 10.5) * angerBoost
            kbSparkTimer = 0.14
            kbSparkKey = vk
            bodySquash.velocity -= 2.2
            headOffsetY.velocity += 44
            earTwitch.velocity += (useLeft ? -6.5 : 6.5)
            headTilt.velocity += (useLeft ? -2.8 : 2.8)
            pupilScale.target = 1.24
        } else {
            bodySquash.velocity -= 1.3
            earTwitch.velocity += (key.prefersLeftPaw ? -3.8 : 3.8)
            headTilt.velocity += (key.prefersLeftPaw ? -1.4 : 1.4)
            pupilScale.target = 1.16
        }

        // Wake up immediately
        sleepiness = 0

        // Spawn floating keycap badge
        if CatSettings.shared.showKeyBadges {
            spawnFloatingKeycap(label: badgeLabel ?? key.badgeLabel, near: pt, now: now)
        }
    }

    func triggerMouseClick(button: Int, isDown: Bool) {
        sleepiness = 0
        if isDown {
            let now = CACurrentMediaTime()
            if CatSettings.shared.activeSkin.renderStyle == .douni || CatSettings.shared.activeSkin.renderStyle == .beagle {
                douniSlapTimer = 0
                douniLeftRaise.target = 0
                douniRightRaise.target = 0
                douniLoafBlend.target = 0
                douniMouseBlend.target = 1.0
            }
            if button == 0 {
                mousePressLeft.target = 1.0
                mousePressLeft.value = max(mousePressLeft.value, 0.35)
                leftPaw.y.velocity += 130
            } else if button == 1 {
                mousePressRight.target = 1.0
                mousePressRight.value = max(mousePressRight.value, 0.35)
                leftPaw.y.velocity += 110
            } else {
                mousePressMiddle.target = 1.0
                mousePressMiddle.value = max(mousePressMiddle.value, 0.35)
                leftPaw.y.velocity += 120
            }
            pupilScale.target = 1.12
            earTwitch.velocity -= 2.2
            if CatSettings.shared.showMouseBadges {
                let label = button == 0 ? L("左键", "LMB", "ЛКМ") : (button == 1 ? L("右键", "RMB", "ПКМ") : L("中键", "MMB", "СКМ"))
                let pt = CGPoint(
                    x: CatPhysics.mouseBaseCenter.x + mouseOffset.point.x,
                    y: CatPhysics.mouseBaseCenter.y + mouseOffset.point.y - 6
                )
                spawnFloatingKeycap(label: label, near: pt, now: now)
            }
        } else {
            if button == 0 { mousePressLeft.target = 0 }
            else if button == 1 { mousePressRight.target = 0 }
            else { mousePressMiddle.target = 0 }
        }
    }

    /// Called by OverlayWindow when the user drags the cat window (triggers scruff-pickup posture when enabled!).
    func setDragging(_ dragging: Bool, dragDx: CGFloat = 0, dragDy: CGFloat = 0) {
        let effectiveDragging = dragging && CatSettings.shared.enableDragAnimation
        let wasDragging = isScruffDragging
        isScruffDragging = effectiveDragging
        if effectiveDragging {
            if !wasDragging {
                scruffStartedHoldingPen = isTabletActive && leftPawOnMouse
                scruffPenStartNib = tabletNib.point
                scruffPenStartAngle = stylusAngle
                scruffHoldTime = 0
                scruffShakeDuration = 0
                scruffShakeDirection = .zero
                scruffShakeLastReversal = -100
                scruffDropTimer = 0
                scruffDragAccumX = 0
                scruffDragAccumY = 0
            }
            scruffDragAccumX += dragDx
            scruffDragAccumY += dragDy
            sleepiness = 0
            dizzyTimer = 0
            fastMouseDuration = 0
        } else {
            scruffDragDx = 0
            scruffDragDy = 0
            scruffDragAccumX = 0
            scruffDragAccumY = 0
            if wasDragging {
                scruffDropTimer = 0.16
                // Cute soft squash bounce when set back down (Video 1 drop settle!)
                bodySquash.velocity -= 2.4
                headOffsetY.velocity += 78
            }
        }
    }

    /// Called by the overlay window when cursor hovers near the cat's tail: whips away flexibly!
    func updateTailHover(canvasPoint cp: CGPoint?) {
        guard let cp, tailTyping.value < 0.25 else { return }
        let seatX = CatPhysics.seatAnchor.x + bodyShiftX.value
        let seatY = CatPhysics.seatAnchor.y
        let hunt = max(0, min(1, huntIntensity.value))
        let agility = max(0, min(1, tailAgility.value))
        let wag1 = sin(tailPhase) * (8.0 + hunt * 5.5 + agility * 4.0)
        let wag2 = cos(tailPhase * 1.3) * (6.0 + hunt * 4.5 + agility * 3.5)
        let huntDrop = hunt * 14.0
        let fx = tailFlick.point.x
        let fy = tailFlick.point.y
        let curl = tailCurl.value

        let root = CGPoint(x: seatX + 34, y: seatY - 6)
        let c1 = CGPoint(x: seatX + 64 + fx * 0.25, y: seatY + 2 + wag1 * 0.35 + huntDrop * 0.4 + fy * 0.22 + curl * 0.35)
        let c2 = CGPoint(x: seatX + 66 + wag2 * 0.4 + fx * 0.65 - curl * 0.45, y: seatY - 26 + wag1 * 0.7 + huntDrop + fy * 0.60 - curl * 0.55)
        let tip = CGPoint(x: seatX + 91 + wag2 * 0.5 + fx, y: seatY - 30 + wag1 * 0.85 + huntDrop + fy)

        var bestDist: CGFloat = .greatestFiniteMagnitude
        var bestPt = tip
        for t: CGFloat in [0.35, 0.58, 0.80, 1.0] {
            let u = 1 - t
            let pt = CGPoint(
                x: u*u*u*root.x + 3*u*u*t*c1.x + 3*u*t*t*c2.x + t*t*t*tip.x,
                y: u*u*u*root.y + 3*u*u*t*c1.y + 3*u*t*t*c2.y + t*t*t*tip.y
            )
            let d = hypot(pt.x - cp.x, pt.y - cp.y)
            if d < bestDist {
                bestDist = d
                bestPt = pt
            }
        }

        if bestDist < 24.0 {
            var ax = bestPt.x - cp.x
            var ay = bestPt.y - cp.y
            let len = hypot(ax, ay)
            if len < 1.0 {
                ax = 0.35
                ay = -0.94
            } else {
                ax /= len
                ay /= len
            }
            let targetX = max(-24.0, min(36.0, ax * 32.0 + (ax >= 0 ? 6.0 : -4.0)))
            let targetY = max(-44.0, min(38.0, ay * 40.0 + (ay < 0 ? -8.0 : 6.0)))
            tailFlick.target = CGPoint(x: targetX, y: targetY)
            tailCurl.target = ay >= 0 ? -18.0 : 20.0
            if tailFlickCooldown <= 0 {
                tailFlick.x.velocity += ax * 240.0
                tailFlick.y.velocity += ay * 280.0
                tailCurl.velocity += (ay >= 0 ? -150.0 : 170.0)
                earTwitch.velocity += 1.4
                tailFlickCooldown = 0.16
            }
            tailFlickHold = 0.30
            tailAgility.target = 1.0
            sleepiness = max(0, sleepiness - 0.15)
        }
    }

    /// Called by the overlay window when cursor strokes across the cat's head or body.
    func registerPetStroke(canvasPoint: CGPoint, delta: CGFloat, isHead: Bool, at timestamp: CFTimeInterval? = nil) {
        guard CatSettings.shared.petInteraction else { return }
        let now = timestamp ?? CACurrentMediaTime()
        lastPetTime = now
        petCursorCanvasPos = canvasPoint
        sleepiness = 0

        let energy = min(delta / 26.0, 0.35)
        if isHead {
            petHeadIntensity = min(1.0, petHeadIntensity + energy + 0.08)
            petBodyIntensity = max(petBodyIntensity, petHeadIntensity * 0.6)
        } else {
            petBodyIntensity = min(1.0, petBodyIntensity + energy + 0.07)
        }

        petStrokeAccumulator += delta
        if !isCurrentlyPetting && petStrokeAccumulator > 45 {
            isCurrentlyPetting = true
            totalPetSessions += 1
            UserDefaults.standard.set(totalPetSessions, forKey: "KuroCat.PetCount")
            UserDefaults.standard.synchronize()
        }

        // Gentle nuzzle toward cursor
        let dx = (canvasPoint.x - CatPhysics.seatAnchor.x) / 60.0
        headTilt.target = max(-0.18, min(0.18, dx * 0.16))
        headOffsetY.velocity += 18
    }

    private func spawnFloatingKeycap(label: String, near pt: CGPoint, now: CFTimeInterval) {
        if edgePeekHold { return }
        if now - lastBadgeTime < 0.38 {
            badgeCascadeIndex = (badgeCascadeIndex + 1) % 6
        } else {
            badgeCascadeIndex = 0
        }
        lastBadgeTime = now

        // Spread fast bursts gracefully so they stay readable like "F O J F E A"
        let spreadOffsets: [CGFloat] = [-10, 14, -22, 26, 2, 36]
        let dx = spreadOffsets[badgeCascadeIndex] + CGFloat.random(in: -3...3)
        let startX = max(55, min(315, pt.x + dx * 0.45))
        let startY = pt.y - 26 - CGFloat(badgeCascadeIndex % 2) * 8

        let badge = FloatingKeycap(
            id: nextBadgeID,
            label: label,
            position: CGPoint(x: startX, y: startY),
            velocity: CGPoint(x: dx * 0.65, y: -36 - CGFloat.random(in: 0...14)),
            rotation: CGFloat.random(in: -0.07...0.07)
        )
        nextBadgeID += 1
        floatingKeycaps.append(badge)
        if floatingKeycaps.count > 16 {
            floatingKeycaps.removeFirst(floatingKeycaps.count - 16)
        }
    }

    // MARK: - 60 FPS Simulation Step

    func step(dt rawDt: CGFloat, windowFrameInScreen: CGRect, scripted: ScriptedFrameInput? = nil) {
        let engine = InputEngine.shared
        let totalDt = max(0, min(rawDt, 0.15))
        let now = scripted?.now ?? CACurrentMediaTime()
        if scripted == nil {
            engine.pollMouse(dt: totalDt, now: now)
        }
        let subSteps = totalDt > (1.0 / 28.0) ? min(4, Int(ceil(totalDt / (1.0 / 30.0)))) : 1
        let dt = totalDt / CGFloat(subSteps)
        for _ in 0..<subSteps {
            stepSingle(dt: dt, now: now, windowFrameInScreen: windowFrameInScreen, scripted: scripted)
        }
    }

    private func stepSingle(dt: CGFloat, now: CFTimeInterval, windowFrameInScreen: CGRect, scripted: ScriptedFrameInput?) {
        time += dt
        edgePeek.target = edgePeekTarget
        edgePeek.step(dt: dt, stiffness: 70, damping: 16)
        // The hang is a full 180° swing, so it needs a stiffer spring than the mask itself or
        // the cat visibly spins into place for a second after it latches.
        edgePeekHang.target = edgePeekTarget > 0.5 ? edgePeekHangTarget : 0
        edgePeekHang.step(dt: dt, stiffness: 150, damping: 21)
        edgePeekReveal.target = edgePeekRevealTarget
        edgePeekReveal.step(dt: dt, stiffness: 110, damping: 20)
        edgePeekPaws.target = edgePeek.value > 0.55 ? 1 : 0
        edgePeekPaws.step(dt: dt, stiffness: edgePeekPaws.target > 0.5 ? 190 : 260, damping: 22)
        if edgePeekHold { floatingKeycaps.removeAll() }

        let engine = InputEngine.shared
        let kpm = CGFloat(engine.currentKPM)
        let activeSkin = CatSettings.shared.activeSkin
        updateSkinSwap(activeSkin, dt: dt)
        let activeKeys = scripted?.activeKeys ?? engine.activeKeys
        let orderedKeys = edgePeekHold ? [] : (scripted?.orderedKeys ?? engine.pressedOrder)
