# Changelog / 更新记录

## [0.1.0-beta.5](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.5) · 2026-12-30

### English

- An automatic glasses animation no longer releases a confirmed position. An interrupted manual gesture still yields to the game without saving an unfinished change.
- A saved raised pair can prepare in three steps during a full fade. Setup stops if normal activation has already started. Removed an unused character lookup from wardrobe checks.
- On reacquisition, an optional read-only `shades_up_native_fit.ini` entry must match the character, model, hair, frame and rig. No personal calibration is included or needed. Regular fits and key bindings keep their existing names.
- The installer now recognizes Beta 4 and its matching Photo Mode helper. Offline tests covered five frame rates, plus 102 installer checks including upgrades from Beta 1–4 and restoration. The public package still needs an in-game retest.

### 简体中文

- 游戏自动触发摘戴动画时，已确认的眼镜位置会继续保持。手动推镜被打断时仍由游戏接手，未完成的动作不会覆盖上次选择。
- 上次已将眼镜推到额头时，可在画面全黑期间分三步准备。正常加载开始后会停止预热。衣柜检查也少了一次多余的角色查询。
- 重新定位眼镜时，只有角色、模型、发型、镜架和骨骼都匹配的鼻梁位置缓存才会生效。`shades_up_native_fit.ini` 为可选的只读文件，安装包不附带个人数据，也不需要手动校准。原有微调与键位继续沿用。
- 安装器新增对 Beta 4 及其配套拍照插件的识别。已通过五档帧率模拟和 102 项安装器检查，覆盖 Beta 1–4 升级与还原。公开包尚待游戏内复测。

## [0.1.0-beta.4](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.4) · 2026-12-27

Thank you, Vodka. I’ve moved to Darner.

感谢 Vodka。现在我转战 Darner 了。

## [0.1.0-beta.3](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) · R7.18 · 2026-12-18

### English

- Reworked the 1.7-second reach in both directions. The left index finger pad targets the frame. The wrist rolls and the other fingers curl as the hand approaches.
- The mod stops its reach when the game takes over and waits for the selected pair to become available again. An interrupted gesture no longer replaces the last confirmed position.
- Shooting and melee block a new hand gesture. If the finger pose cannot be resolved safely, the glasses can still move without the arm.
- The installer recognizes the public Beta 1 and Beta 2 builds. It verifies the original backup and pairs the optional Photo Mode helper with the right version. Shortcuts, selected frames and per-hair fits are preserved.
- Offline tests cover moving head and arm poses, game animation handoff at five frame rates, and 60 installer checks. The public ZIP still needs in-game testing.

### 简体中文

- 重做上推和下拉动作，全程约 1.7 秒。左手食指指腹对准镜框，手腕随动作转动，其余手指逐渐收拢。
- 遇到游戏原生摘戴动画时暂停手势，等选定的眼镜重新可用再恢复。中断的动作不会覆盖上次确认的位置。
- 射击或近战时不再起手。无法可靠定位手指时，眼镜仍可切换位置。
- 支持从公开版 Beta 1、Beta 2 升级。安装器核对原版备份和对应版本的拍照插件，保留按键、选定的眼镜和发型微调。
- 已通过动态姿势模拟、五档帧率下的动作交接测试和 60 项安装器检查。公开安装包尚待实机验证。

## [0.1.0-beta.2](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.2) · R7.11 · 2026-12-16

**Windows x64 PC · Story Mode · Pre-release**

- Fixed detection of Jason’s black Square Shades. When standard slot detection misses a pair, the mod checks worn items against 333 regular and 251 extra eyewear IDs.
- Kept the last selected pair and its position separate for Jason and Lucia. Other pairs stay untouched, and putting the selected pair back on resumes the lock.
- Added a second position check after animation updates. Cinematic cameras, cutscenes, scripted actions and temporary outfits can now retain the selected frames without replaying the gesture.
- Updated the optional VISE helper to handle pauses during cinematic cameras and keep the player’s position when the companion is absent.
- Added an upgrade path for Beta 1 installations that preserves the original Kerosene backup and saved fits.

**仅限 Windows x64 PC 单人剧情 · 预发布版**

- 修复杰森黑色方形墨镜无法识别的问题。常规检测遗漏时，用角色身上的单品对照 333 个常规眼镜编号和 251 个额外编号。
- 杰森和露西娅各自记住选定的一副眼镜及位置。换其他眼镜时不干预，戴回原来那副就会恢复。
- 动画更新后再次检查位置，改善电影镜头、剧情过场、回家等动作和临时套装下的镜架回落。修正时无需重新抬手。
- 更新可选的 VISE 拍照插件，支持电影镜头暂停。同伴暂时离开时，主角仍可保持原位。
- 支持从安装器版 Beta 1 升级，保留 Kerosene 原版备份和发型微调。

[Testing and limits](docs/Guide.md#compatibility-and-testing) · [测试范围与限制](docs/Guide.zh-CN.md#平台和测试范围)

## [0.1.0-beta.1](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.1) · Windows PC only

**Created by JokerXue** · AI programming assistance by **Iris (ChatGPT)** · Based on **Kerosene v0.11.1-alpha**.

- Raise and lower the equipped glasses with Num 5 or the Wardrobe action. An optional custom hand gesture follows the movement.
- Keep independent choices for Jason and Lucia, including the nearby companion after a character switch.
- Keep a settled glasses position in the built-in paused Photo Mode with the optional VISE helper.
- Use Close and Full starting fits. Save height, forward offset and tilt per character and hairstyle.
- Restore automatic movement or reset only the current hairstyle.
- Install and restore a checked Kerosene build with a bilingual Windows utility. Manual installation is supported.

**仅限 Windows PC 单人剧情模式。** 小键盘 5 或衣柜菜单一键推镜，支持自定义键盘或手柄组合键。安装可选的 VISE 拍照插件后，进入游戏自带的暂停拍照模式也能保持已确认的镜架位置。抬手动作可以单独关闭。杰森和露西娅各自记忆，切人后身边的同伴继续保持。贴头和厚发两档起点，按角色和发型保存高度、前移、倾角。支持恢复当前发型默认值，或交还游戏自动控制。提供中英文安装还原工具和手动安装说明。

This is a beta candidate. The integrated development build was tested in game. The distribution build has been checked offline. [Scope and installation](README.md) · [中文版](README.zh-CN.md)
