# KuroCat 产品更新进度、Bug 追踪与开发铁律文档

> **所有 AI Agent 与开发者在修改代码、回退提交或发版前，必须先完整阅读本文档！**  
> 每次完成功能改动、Bug 修复或版本发布后，必须同步更新本文档对应条目。

最后更新：2026-12-03（当前最新线上版本：`v1.7.1`）

---

## 一、不可违背的产品铁律（修改 / 回退前必查红线）

> 以下条目均为用户明确确认过的核心体验规范。**任何后续重构或 `revert` 操作都绝不允许破坏或顺手回退以下任何一条！**

1. **【红线 · 视觉】被拎起时的前臂必须和坐着时的前臂保持完全一致的外观与配色**
   - 拖拽拎起状态下的前臂（`drawDragLimb` 非背侧前臂）必须严格复刻坐姿（`drawIdleFrontLeg`）的绘制顺序与材质逻辑：
     1. 肩部从透明平滑渐隐（`0.04 → 0.32`）过渡到 `palette.legs`（或胸毛底色规则一致）；
     2. 完整映射叠加皮肤自定义 `leftArm` / `rightArm` 区域与花纹（如三色柯基 `mori-corgi-sanse` 的黑段/白爪袖）；
     3. 再绘制 `palette.paws` 爪套与爪缝线条。
   - **三端（macOS / Windows / Linux）及网页工坊必须保持一致**，绝不允许出现“坐着白转黑转白、拎起来变成黑转棕”之类的割裂。
   - **回退拖拽姿态时，绝不允许把前臂配色统一修复一起回退丢掉！**

2. **【红线 · 交互】拖拽拎起姿态与交互规范**
   - **默认姿态**：保持经典**正面拎起长猫**样式（`v1.5.2` 形态，携带键盘与鼠标/数位板），不要擅自改成 3/4 侧身拱背或出现双下巴、后颈峰遮挡耳朵。
   - **原位跟手拖拽**：按住哪儿就从哪儿原位拖动窗口，**不要**每次拖拽都强制把小猫窗口跳/滑到后颈对齐光标。
   - **听歌保留耳机**：听歌触发 2.5D 耳机与飘动音符时，拖拽期间必须继续绘制 `drawMusicHeadphones`（锚定至 `headCenter` 随摆动自然贴合），不可消失。

3. **【红线 · 性能】喷枪（Airbrush）等笔刷渲染性能不可回退**
   - 喷枪笔画会沿路径密集盖章（`stepDist = max(1.4, radius * 0.34)`），严禁每帧逐点实时计算径向渐变或每帧缓存全未命中：
     - macOS：必须使用按颜色缓存的 64×64 预烘焙 `CGImage` 印章；
     - Linux：必须使用按颜色缓存的 64×64 `cairo_surface_t*` 印章；
     - Windows：使用缓存的 64×64 PARGB 印章 + `InterpolationModeBilinear`（禁止软光栅 `HighQualityBilinear`）。

4. **【红线 · 跨端一致性】四端坐标源与发版顺序**
   - `shared/rig.json` 是头部与身体坐标换算参数的唯一来源；改参数必须先改 `shared/rig.json` → 跑 `python3 scripts/gen-rig.py` → 跑 `bash scripts/check-rig.sh`。
   - 任何核心修复与交互改动必须同步覆盖 **macOS (`Sources/`)、Windows (`windows/src/`)、Linux (`linux/src/`)** 三端；修改版本号必须同步更新 6 处：`Resources/Info.plist`、`Sources/AppDelegate.swift`、`windows/resource.rc`、`windows/app.manifest`、`windows/src/main.cpp`、`linux/src/main.cpp`。
   - 若皮肤格式或上限升级（如 `formatVersion 2`、`minAppVersion`），必须**先发布桌宠新版本，再上线皮肤工坊**。

5. **【红线 · 安全】自动更新必须校验后才能安装**
   - 唯一可信来源是 GitHub Release（`chanke17/KuroCat`）：`/repos/chanke17/KuroCat/releases/latest` 为每个资源返回 `"digest": "sha256:<hex>"`。
   - 安装包可从 GitHub 或 WorkBuddy 镜像下载，但**只有 SHA-256 与 GitHub 公布的 digest 一致时才允许安装**；下载地址由常量 + 校验过的版本号拼出，**绝不使用 JSON 里返回的 URL**。
   - GitHub 不可达时，镜像 `version.json` 只能「提示有新版」，点击更新只打开下载页，**绝不安装未校验的文件**。
   - macOS 额外校验解压出的 `KuroCat.app` 代码签名（正式签名版需与当前 App 的 designated requirement 一致）；**禁止再用 `osascript … with administrator privileges` 提权替换**，目录不可写时改为打开下载页。
   - 共享实现：`shared/UpdateVerify.hpp`（Windows / Linux），测试：`tests/update-verify/update_verify_test.cpp`。

6. **【红线 · 提交前校验】**
   - macOS 本地/CI 提交前必须通过：`bash scripts/check-rig.sh`、`bash scripts/check-skins.sh`、`bash scripts/check-eye-closure.sh`、`tests/skin-format/parse_test.cpp`、`tests/update-verify/update_verify_test.cpp`、`./build.sh`（需要 `cmake`）；改动耳机/音乐检测时另需 `scripts/gen-music-players.py --check` 与 `tests/music-players/music_players_test.cpp`。
   - 皮肤工坊提交前必须通过：`node scripts/validate-community.mjs`。

---

## 二、明确待修 Bug 与待办进度（Backlog）

| 优先级 | 状态 | 问题描述与明确要求 | 涉及端 | 备注 |
|---|---|---|---|---|
| **P0** | 已修复，未发布 | Linux X11 属性查询捕获异步错误，避免 Wayland/XWayland 下 SIGTRAP（#111）。 | Linux | 待原环境复测 |
| **P1** | 已修复，未发布 | XQueryPointer 无子窗口时仍接受变化的根坐标（#110）；Async 回退按前台键盘布局解析主键区 VK，避免 Colemak 等布局出现重复键与提前释放（#112）。 | Linux / Windows | 已添加键盘回归，待原环境复测 |
| **P2** | 已实现，待实机验证 | **密码框闭眼**：系统识别出密码框获得焦点时闭眼，并暂停按键动画、键帽提示和按键音效。 | macOS / Windows / Linux | 使用 Secure Event Input / 辅助功能、UI Automation 或 AT-SPI 的焦点元数据。 |
| **P1** | 🟢 已修复（分支 `fix/music-detection-now-playing`，待发版；三端 CI 已通过，Windows / Linux 待实机验证） | **打开 GarageBand / Logic 即戴耳机；v1.7.1 起浏览器播放不再戴耳机**：根因是「输出流已打开」≠「正在播放」（DAW 空闲也常开音频引擎），v1.7.1 又用白名单把浏览器排除。现三端统一改为以系统「正在播放」为主信号：macOS 读取 Now Playing（内置 `third_party/mediaremote-adapter`）、Windows 读取 SMTC 并要求会话峰值 > 0、Linux 接受任意 MPRIS `Playing` 播放器；白名单降为兜底并收敛到 `shared/music-players.json` 单一来源。 | macOS / Windows / Linux | 设计与实测：[music-detection-design.md](music-detection-design.md)；后续：DAW 前台时的「作曲」状态（新功能，未开始） |
| **P2** | ✅ **已完成** | **README 与官网赞赏入口**：三语 README 加入赞赏码，官网中英文导航复用赞赏弹窗，图片宽度 260px。 | 文档 / 官网 | 使用作者提供的微信赞赏码 |
| **P2** |  🟡 三端代码已同步并完成 Windows 逐边出图验收，**待 macOS / Linux 实机复测**  | **拖到屏幕外沿扒住边缘只露眼睛**：上下边缘松手后整只猫挂在屏幕外，**只有眼睛那一带和两只前爪露在屏内**（眼睛在边缘上方、爪子搭在边缘线上被切掉一半＝钩住），**耳朵、下巴、身体、桌面全部藏在边缘后**；鼠标靠近时靠**同一对前腿撑起身子探出一截**（这时才看到整个头和一点胸口），移开再缩回去，**整只猫不会滑出来、桌面不会跟着抬头**。左右边缘与上下**完全同构**：整只猫绕头转 90° 挂在竖边上（左 +90°、右 -90°），顶边绕头**倒挂 180°**，左右与底边保持正立、**不再歪头**。贴边是**吸附状态**：松手后停在边缘不动，必须把猫拖回屏内超过约 46px 才解锁；对边角只锁一条边，不会来回闪。贴边后不再跟着敲键、甩鼠标、生气、眩晕、躺下或团身；眼睛仍看光标，耳机留在头上，点击判定与遮罩同步。设置 → 互动可关闭，默认开启。编辑、绿幕和换肤过程中不贴边。 | macOS / Windows / Linux | 计算在 `shared/EdgePeek.hpp`（macOS 副本 `Sources/EdgePeek.swift`，同一套数字），测试 `tests/edge-peek/edge_peek_test.cpp`（通过）。实现要点：① 停靠距离 `kLedgeReach = 8px`：头心离边缘只有 8px，眼睛（头心上方 2px）刚好在边缘上方；可见区的上沿取 `clipBottom × 0.6`（约眼睛上方一线），所以**耳朵与下巴都在遮罩外**。② 可见区 = **（眼睛扁椭圆 ∪ 两只爪子圆盘）∩ 屏幕边缘半平面**：Windows 对完成的 DIB 做 alpha 遮罩（GDI+ clip 挡不住键盘跑马灯的 PathGradientBrush），Linux 离屏 surface + cairo 裁剪，macOS CG 裁剪。③ 爪子横向 `kPawOffset = 46px`，画在**边缘线上**（不再用坐姿的爪位），被边缘切掉一半、读作“手指扣住边沿”；扒边时**直接复用角色自己的前腿**（`drawFrontPaws` 把 `lPos/rPos` 按 `edgePeekPaws` 弹簧插值到边缘线上的落点），扇面那一遍跳过、在头部之后 `overlay` 重绘一次，两对腿互斥。④ 鼠标揭示是**内容抬升**：`revealLift = reveal × kRevealTravel(46px)` 只作用于 `seatY / headCenter`，窗口、遮罩边界与桌面道具都不动，所以爪子始终扣在边缘线上；`kRevealOpen = 0.62` 把眼睛扁椭圆打开到整个头 + 一点胸口，身体与桌面仍在线下。⑤ 锁存：触边 10px 上锁，**从停靠位再拖回 46px 才解锁**（`parkedPen`），否则吸附后下一帧就会掉下来。⑥ 弹簧：peek 70/16、hang 150/21（倒挂/侧转不拖沓）、reveal 110/20、paws 190 推出 / 260 收回。⑦ `hitTest` 用与渲染完全相同的 `peekMask` + `maskContains`（含爪子圆盘），露出来的部分都能点、能拖。⑧ **停靠中打字不再抖动**：`triggerKeyDown` 在 `edgePeekHold` 时直接返回（不敲爪、不点头、不甩耳），`recentLeftKey_/recentRightKey_` 的 0.14s tap-hold 记忆在停靠时清空，`headOffsetY.target` 停靠时锁死 0——停靠时姿态采样（`poseOf`）必须恒定，否则每帧都会把窗口推着走。实测停靠中连续打字 240 帧：`bodyShiftX`/`headOffsetY` 由修复前的 0～4.87px、0～3.58px 变为恒 0，窗口零位移。另修复 macOS `CatRenderer.hitTest` 变量先用后声明、MinGW `build.bat` 缺 `-lhid`、`build.bat` 里 `echo ==^>` 被 cmd 解析成重定向生成 `Building` / `Built` 垃圾文件，以及 `%ERRORLEVEL%` 在括号块内被提前展开导致**编译失败仍打印 Built successfully**（改用 `if errorlevel 1`）。验收：Windows 用文件驱动调试钩子逐边导出完成帧（底 / 顶 / 左 / 右 × 停靠 / 全揭示）核对观感：停靠态只剩眼睛与两爪、揭示态才露出整个头；钩子已在提交前移除。`tests/edge-peek`、`tests/skin-format`、`tests/update-verify`、`tests/key-sound` 与 Windows 构建均通过。 |
| **P1** | 🟢 已纳入 v1.7.0（待 Windows 实机复测） | **Windows 单次按键重复键帽（#75）**：按设备和来源隔离持键，关联跨源手势，释放后 Async 防重触发，清理拔除设备。 | Windows | PR [#88](https://github.com/chanke17/KuroCat/pull/88)；macOS C++17 回归、项目检查及构建、MinGW 编译通过；Windows 11 26H2 实机验证待完成 |
| **P0** | ✅ **已发布（v1.7.0）** | **macOS 使用键盘改键工具（如 Karabiner-Elements）时运行 1–2 小时后卡死**：部分键盘被独占导致 `IOHIDManagerOpen` 报错，`tryStartHID()` 每 1.5 秒新建管理器并泄漏内核 HID 连接。现复用同一个管理器，仅权限被拒视为失败。 | macOS | PR [#87](https://github.com/chanke17/KuroCat/pull/87)；Windows / Linux 无同类问题 |
| **P1** | 🟡 已纳入 v1.7.0（待 Windows 原环境复测） | **B站直播姬能选窗口但捕获空白**：Windows 绿幕改为全新普通 HWND（APPWINDOW、固定标题栏/边框），进入/退出重建并重绑输入、会话通知和定时器；客户区独立定尺，使用不透明绿幕 DIB + WM_PAINT/WM_PRINT，禁用穿透、全屏自动隐藏与 1px 移屏。 | Windows | 已通过 MinGW 交叉编译与指定源码自检；尚未在直播姬 / OBS / 抖音实机验收 |
| **P0** | ✅ **已发布（v1.6.0）** | **被拎起的手臂与坐下的手臂状态/颜色不一致（回归）**：已在 macOS / Windows / Linux 三端 `drawDragLimb` 恢复与坐姿 `drawIdleFrontLeg` 完全一致的肩部透明渐隐（`0.04→0.32`）+ `legs` + `leftArm`/`rightArm` 自定义花纹 + `paws` 爪套（`0.74→0.85`）；同时按用户要求取消了强制把窗口滑到后颈对齐光标的行为，恢复原位跟手拖拽。 | macOS / Windows / Linux | 已通过测试并渲染三色柯基坐姿 vs 拎起对比图验证 |
| **P1** | 🟡 跟进中 | **社区旧版头壳（`skull`）皮肤原文件迁移**：社区皮肤 `Dora`、`手绘侏儒兔` 仍使用 `skull` 部位（工坊打开会弹一键迁移提示，原文件暂未改，待与作者沟通）。 | KuroCat-Workshop | 见 `KuroCat-皮肤工坊修复交接.md` |
| **P1** | 🟡 长期规划 | **网页专属造型同步到桌宠端**：社区皮肤「大喵」「奶咪」使用的造型目前仅网页工坊支持，导入桌宠会退化为普通小猫（工坊已加 ⚠ 提示）。 | 三端渲染器 | 后续版本按需补齐 |
| **P0** | ✅ **已纳入 v1.6.2** | **自动更新无完整性校验**：三端此前从 `kurocat-download.app.workbuddy.host` 下载 `version.json` 与安装包，没有任何签名/哈希校验，下载地址也来自 JSON；macOS 还可通过 `osascript … with administrator privileges` 提权。镜像被攻破即可向所有点「立即更新」的用户推送任意程序（并继承输入监控权限）。现改为以 GitHub Release 的 SHA-256 为准校验后再安装，见红线第 5 条。 | macOS / Windows / Linux | 已合并至 `main`（[#64](https://github.com/chanke17/KuroCat/pull/64)） |
| **P1** | ✅ **已纳入 v1.6.2** | **完整多语言 + 俄语**：英文界面此前仍有大量中文（macOS 全部更新弹窗、`showInfoAlert`「好」、Linux GTK 对话框、换装间、皮肤导入/删除提示等）。现三端所有界面文案改为 简体中文 / English / Русский 三语，设置里可选；皮肤解析错误、Linux 安装脚本、`.desktop`、macOS 权限说明也已本地化。README 默认改为英文（`README.zh-CN.md`、`README.ru.md`），皮肤格式文档新增英文/俄文版。 | macOS / Windows / Linux / 文档 | 已合并至 `main`（[#65](https://github.com/chanke17/KuroCat/pull/65) / [#68](https://github.com/chanke17/KuroCat/pull/68)） |
| **P1** | ✅ **已纳入 v1.6.2** | **混合分辨率双屏切换焦点时桌宠消失**。全屏判断改为按前台窗口实际所在的屏幕比较。 | macOS | [#51](https://github.com/chanke17/KuroCat/issues/51) / [#53](https://github.com/chanke17/KuroCat/pull/53) |
| **P1** | 🟡 已发布签名政策，申请 SignPath Foundation 中 | **Windows 发布物签名与安全产品拦截**。CI 已接入 SignPath；[代码签名政策](CODE_SIGNING_POLICY.md) 已上线（README 三语与官网页脚均有链接），待 SignPath Foundation 审核通过后配置 `SIGNPATH_*` 凭据。之后每次发版的 Release 说明也需带上「Code signing policy」链接。Defender 隔离待 Microsoft 分析。 | Windows | [#41](https://github.com/chanke17/KuroCat/issues/41) / [#25](https://github.com/chanke17/KuroCat/issues/25) |
| **P1** | 🟡 已补恢复逻辑，待原环境复测 | **云桌面按键与自启 UAC**。登录自启使用普通权限，补齐虚拟 Delete 键映射，普通键只走回退通道时重新注册原始输入和键盘钩子。 | Windows | [#57](https://github.com/chanke17/KuroCat/issues/57) / [#67](https://github.com/chanke17/KuroCat/pull/67)，纳入 v1.6.2 |
| **P1** | 🟡 已调整检测，待原环境复测 | **实际全屏后桌宠仍然显示**。检查覆盖所在屏幕的可见窗口，包括高于普通层级的全屏窗口。 | macOS | [#59](https://github.com/chanke17/KuroCat/issues/59)，纳入 v1.6.2 |
| **P1** | ✅ **已发布（v1.7.0）** | **Linux X11 高 DPI 下视线与抚摸区域偏移**。XInput2 光标使用根窗口像素，比较前将 GTK 窗口几何换算到同一坐标系。 | Linux | PR [#74](https://github.com/chanke17/KuroCat/pull/74)；GTK 回退与 Wayland 坐标路径沿用现有逻辑 |
| **P1** | 🟡 已加鼠标位置回退，待原环境复测 | **Wayland 原生窗口中的光标无法驱动视线跟随**。XWayland 坐标停更时以现有 evdev 鼠标位移估算，收到实际坐标后重新对齐。 | Linux | [#39](https://github.com/chanke17/KuroCat/issues/39) / [#67](https://github.com/chanke17/KuroCat/pull/67)，纳入 v1.6.2 |
| **P2** | ✅ **已纳入 v1.6.2** | **无键鼠输入时听歌动画掉帧**。Windows 和 Linux 播放音乐时至少按约 30 FPS 调度，macOS 已随 v1.6.1 修复。 | Windows / Linux | [#52](https://github.com/chanke17/KuroCat/issues/52) / [#67](https://github.com/chanke17/KuroCat/pull/67) |
| **P2** | ✅ **已纳入 v1.6.2** | **身体倾斜时缓存花纹方向不一致**。Linux 缓存中立姿态下的花纹，绘制时套用身体变换，与 macOS 和 Windows 的动态花纹行为一致。 | Linux | [#56](https://github.com/chanke17/KuroCat/issues/56) / [#67](https://github.com/chanke17/KuroCat/pull/67) |
| **P2** | ⚪ 按设计保留 | **耳机杯位置与猫耳不匹配**：耳机位置为整体美观有意调整，不严格扣在猫耳上，不修复（issue 已关闭）。 | 三端渲染器 | [#60](https://github.com/chanke17/KuroCat/issues/60) |
| **P2** | ✅ **已纳入 v1.6.2** | **经典小黑猫手柄模式**：长尾绕三圈悬住面朝小猫的手柄，单键和双键实时抬爪并显示气泡。支持 Xbox、PlayStation、Nintendo Switch 首次选择和设置切换。 | macOS / Windows / Linux | [手柄设计](gamepad-mode-design.md) |
| **P2** | ✅ **已纳入 v1.6.2** | **始终保持狩猎姿态**：设置开启后保持捕猎圆眼和低伏姿势，暂停自动睡眠和摇鼠眩晕。 | macOS / Windows / Linux | [#70](https://github.com/chanke17/KuroCat/pull/70) |
| **P2** | ✅ **已纳入 v1.6.2** | **按键气泡随系统键盘布局**：气泡显示当前布局的基础字符，猫爪和键盘动画仍依据实体键位。 | macOS / Windows / Linux | [#71](https://github.com/chanke17/KuroCat/pull/71) |
| **P2** | 🟢 已修复，待发布 | **按键气泡和键帽的字形回退**：Shift 等符号和鼠标键的中文标签缺字时，使用系统已安装的其他字体绘制。手柄按键气泡和编辑模式的缩放提示同样回退。 | Linux | 通过 PangoCairo 回退字体 |
| **P2** | 🟢 已建机制 | **官网桌宠与工坊 `renderer.js` / `spec.js` 保持单源同步**：通过 `scripts/sync-web-renderer.sh` 与 `scripts/sync-web-spec.sh` 由 `check-rig.sh` 自动卡点。 | 官网 / 工坊 | CI 已强制校验 |
| **P1** | ✅ **已发布（v1.6.3）** | **渐变手臂/前腿抬手抓鼠标时出现明显水平分割线**：三端 `drawLimb` 此前会在自定义 `partGradients` 或 `paws != legs` 的手臂上直接叠加 `steps * 0.72` 硬边缘爪套（`colorpoint` 下 `drawLimb` 亦未优先使用 `partGradients`，且 Windows 渐变终点落在 `1.0` 而非 `0.78`）。现已在 macOS / Windows / Linux 统一改为平滑过渡爪套（`0.70 → 0.86` 透明渐显，与 `drawDragLimb` 一致），当 `paws == partGradients.to` 时跳过叠加，坐姿与抬手完全一致。 | macOS / Windows / Linux | 已通过 `dongfeng` 与 `curve-regions-demo` 坐姿/抬手渲染对比及全部回归校验 |
| **P1** | ✅ **已发布（v1.6.3）** | **手柄模式扩展到全部普通皮肤**：按渲染风格判定，支持呆猫、狸花猫和导入皮肤。手柄尾巴沿尾根至尾尖复用渐变、色块、尾尖色、花纹和 v2 尾巴贴图。小豆泥和大比格保持各自的键鼠姿态，连接手柄时隐藏键位提示。 | macOS / Windows / Linux | [手柄设计](gamepad-mode-design.md) |
| **P1** | ✅ **已发布（v1.6.3）** | **Windows 手柄布局提示被遮挡、空闲设备抢占输入**：首次布局提示置顶且初次展示不抢焦点。按实际输入在各 XInput 槽位与 Raw Input HID 之间切换，支持旧版 XInput DLL 和带尾部填充的 HID 报告。 | Windows | 待实体手柄复测 |
| **P1** | ✅ **已发布（v1.6.3）** | **比格瞳（`beagle`）多姿态对齐源 PSD 修正**：修正皮肤工坊、官网与三端桌宠的左右耳及睡姿耳/眼眶反转问题；常态头放大并拉宽眼距、左爪收于左耳后方消除截断感；睡姿补齐露出的白色后脚；拎起态头部保持不动、补齐双后脚且四肢/尾巴/双耳围绕根部定点摆动，去除误画汗滴；生气态按 PSD 交替显示一点汗与两点汗。 | 皮肤工坊 / 官网 / macOS / Windows / Linux | 已更新图集、预览图与全部回归校验 |
| **P1** | ✅ **已发布（v1.6.3）** | **手柄尾巴外弧被右脸颊和右肩键截断**：尾根仍从臀后伸出，前后层在外弧悬空处共用同一条曲线，跨过脸颊和肩键的部分连同第一圈绘制在前景。 | macOS / Windows / Linux | [手柄设计](gamepad-mode-design.md) |
| **P2** | ✅ **已完成** | **收录社区鸿蒙 PC 移植版**：README（英 / 中 / 俄）「生态与工具」表格新增 [kurocatforharmonyos](https://github.com/544138272/kurocatforharmonyos) 入口，注明未上架官方市场、通过 DevEco Studio 安装及 Dock 图标限制。 | 文档 | [#66](https://github.com/chanke17/KuroCat/issues/66) |
| **P2** | ✅ **已发布（v1.7.0）** | **换肤过渡动画**：切换皮肤时新猫从左侧滑入、两猫顶头、旧猫从右侧滑出淡出（约 2 秒），设置可关闭（默认开启）。小豆泥、大比格及手柄姿态保持即时切换。时长与位移曲线由 `shared/SkinSwap.hpp` 统一供 Windows / Linux 使用，与 macOS 一致。 | macOS / Windows / Linux | [#76](https://github.com/chanke17/KuroCat/pull/76) |
| **P2** | ✅ **已发布（v1.7.0）** | **触控板模式（macOS）**：指针设备是触控板（MacBook 内置触控板或外接 Magic Trackpad）且没有独立鼠标时，桌上的小鼠标换成一块 Magic Trackpad 式的整面玻璃触控板，键盘不变；左爪跟随指针在玻璃上的位置，拎起时随键盘一起带走，点击和滚动不改变触控板外观。数位板连接时数位板优先。「设置 → 互动 → 触控板」可选自动检测、始终显示触控板或始终显示鼠标。 | macOS | PR [#86](https://github.com/chanke17/KuroCat/pull/86)，[触控板设计](trackpad-mode-design.md) |
| **P2** | ✅ **已发布（v1.7.0）** | **机械键盘立体键帽、机械轴音效与小猫呼噜声（白噪音）**：三端键盘改用 3D 机械键帽外观，内置实时合成红/茶/青轴敲击声与小猫呼噜声（默认「摸头与睡觉」触发，可选「常驻白噪音」，进入生气或眩晕时停止）。 | macOS / Windows / Linux | 代码实时合成（零额外音频依赖 / 资源体积） |
| **P2** | ✅ **已完成** | **Windows 设置窗口控件视觉统一**：开关、下拉框、滑块与文字标签统一为与窗口框架同风格的自绘外观（浅色 / 深色随系统），悬停缓入缓出、手形光标只在控件可点击处出现，重绘全部经离屏缓冲一步完成（切换页签不再闪烁）；交互上开关仅在本体上响应（标签文字等同空白处），点击空白处与收起下拉列表后焦点回到窗口、鼠标点击不留焦点框，下拉列表按内容定高（整行显示，超出 8 行出滚动条）；布局上各页签行距统一为 38 px、同一列的开关对齐于一条竖线，「换肤动画」独占一行，「键盘音效」「呼噜声」的下拉框与「手柄模式」左对齐，标题栏图标为托盘猫头。设置项、默认值与注册表格式均未变。 | Windows | 仅改动 `windows/src/main.cpp` |

---

## 三、历史版本更新与 Bug 修复全量记录

### 未发布

- Linux 贴边输入区域仅在量化姿态变化或手柄姿态变化时更新；退出贴边时恢复普通输入区域。
- #112：保留 Windows 内核已应用的 Scancode Map，不在 Raw Input 重复映射；Async 回退按前台布局查询主键区 VK，修复重复键和持键提前释放。

- 集成 PR #104、#106、#108、#107、#101、#103、#95 与 a17ed2a；保留各分支提交祖先。
- 修复密码输入计数/KPM 泄露、辅助进程退出与 AT-SPI 回调生命周期、Windows 设置边框/行数/焦点、Linux Peek 输入区域和高 DPI 离屏绘制；统一 settled sample 与遮罩坐标。
- 修复 #111 X11 属性查询异常导致崩溃、#110 Wayland 光标采样冻结、#112 自定义键盘布局下 Async 回退 VK 与实体键位不一致；实体 Windows / Linux 环境待复测。

- **耳机检测改为系统「正在播放」信号（三端）**：修复打开 GarageBand / Logic（空闲时也常开音频引擎）即戴耳机，以及 v1.7.1 起浏览器（YouTube / B 站）播放不再戴耳机的问题。macOS 27.2 实测：Apple Music、Safari、Chrome 均登记 Now Playing，GarageBand 空闲与播放时都不登记。
  - **macOS**：新增 `Sources/NowPlayingMonitor.swift`，通过内置 `third_party/mediaremote-adapter`（BSD-3，`/usr/bin/perl` 加载框架，15.4+ 可用，无权限弹窗）读取 Now Playing；启动时先自检，之后常驻一个 `stream --no-diff` 进程（退出后 2→60 秒退避重启）。`playing == true` 且 `playbackRate > 0`、且不是 KuroCat 自身时视为播放。与 Windows 一样每次轮询同时检查原白名单：Now Playing 一次只显示一个 App（暂停的 Safari 视频可能盖住正在播放的 Spotify），且首次自检、`stream` 重启、自检失败期间不可用；失败均会退避重试（自检失败最长 10 分钟）。`build.sh` 用 cmake 编译该框架并打包至 `Contents/Frameworks`，签名改为先签内嵌代码再签 App（不再 `--deep --identifier`），指定要求不变。
  - **Windows**：新增 `windows/src/Smtc.cpp`（原生 WinRT ABI，运行时加载 `combase.dll`，Win7/8 仍可启动）。非系统、非自身且峰值 > 0 的音频会话，在 SMTC 报告有应用 Playing 或其进程在白名单内时视为播放。MinGW 构建无 SMTC，仅用白名单。
  - **Linux**：任意 MPRIS 播放器（含 Chromium / Firefox）`PlaybackStatus == "Playing"` 即可，删除 Linux 白名单，保留排除自身 PID。
  - **白名单单一来源**：`shared/music-players.json` → `scripts/gen-music-players.py` 写入 `shared/MusicPlayers.hpp` 与 `Sources/AppDelegate.swift` 的标记块，`gen-music-players.py --check`（CI）校验是否过期；每个播放器只保留一个有出处的标识（macOS 以 Info.plist 或 Homebrew cask 为准），删除猜测的变体。

- #96：三端隐藏与全屏隐藏显式清零呼噜目标；macOS 屏幕休眠同样淡出，音频启动失败后等待 1.5 秒重试。
- #96：Linux 头部缓存移除缩放、倾斜维度，绘制时变换；转头点头按 1/16 量化，缓存最多 32 张。Flat 仍经过 projectHead3D，保留姿态维度以跟随花纹。
- #89：Windows / Linux OBS 隐藏桌面时以原桌面位置计算视线，禁止逻辑位置的抚摸命中。macOS 仅改变窗口层级。
- #99：Windows waveOut 使用 48 kHz 双声道、六个 10 ms 缓冲，启动预填充、按队列顺序回收和 5 ms 等待上限；保留合成器跨块状态。VoiceMeeter 原环境听感仍需实机确认。
- 音效变体按每类按键避免连续重复，删除不可达分支与冗余钳制；CI 增加键盘状态测试，三语 README 补充麻将音与默认呼噜设置。

### `v1.7.1`（2026-12-02）

- **密码框闭眼**：密码框获得焦点时闭眼，并暂停按键动画、提示和音效。
