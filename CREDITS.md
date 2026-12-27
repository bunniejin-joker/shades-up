# Shades Up · Credits / 制作与鸣谢

## JokerXue

**Creator, project lead, gameplay design, in-game testing and visual tuning**  
**主创、大方向与玩法设计、实机测试、视觉调校**

The project began with a simple brief from JokerXue. Buy a pair, put it on and press one key to push it up. No trip indoors and no manual pose recording for every new frame.

- Defined the one-key toggle, on-screen gesture and return to automatic movement.
- Compared the game’s natural gesture against the mod on the same frame and hairstyle. Identified clipping on thick hair and floating frames above short braids. Directed the two-profile design and fine-tuned the offsets through repeated in-game comparisons.
- Required separate fits for Jason and Lucia, tested the raised and lowered positions and specified which adjustments should follow a hairstyle.
- Found that the nearby companion lost their chosen position on a character switch. Verified the fix in both directions during development.
- Reported the Photo Mode reset and confirmed that Jason kept his shades raised during the shot and after returning to play.

想法来自 JokerXue。买一副新墨镜，戴上，按一下就能推到额头。换眼镜不必重新进屋采样。

- 设计一键上下切换、抬手动作和恢复游戏自动控制的使用方式。
- 用同一副镜框对照游戏自然抬镜，发现厚发穿模、贴头辫悬空，提出两档方案并反复调校高度和前移。
- 坚持杰森和露西娅各用自己的基准，分别参与实机采样，确定三项微调按角色和发型保存。
- 发现切人后同伴的眼镜会掉回鼻梁，在开发版中双向切换并验证修复效果。
- 发现拍照时眼镜会掉回鼻梁，并实测确认杰森在拍照期间和退出拍照后都能保持抬镜。

## Iris (ChatGPT)

**AI programming assistance · AI 编程协作**

Iris is the project nickname for ChatGPT. It assisted with the eyewear logic, gesture implementation, Kerosene integration, Photo Mode support, automated simulations, installer, rollback checks and documentation. The in-game judgments and acceptance decisions came from JokerXue.

Iris 是 ChatGPT 在此项目中的署名。协助编写镜架控制、推镜动作、菜单整合、拍照模式支持、模拟测试、安装还原工具和说明文档。实机手感、外观取舍及验收由 JokerXue 决定。

## Kerosene and upstream contributors / 原作与上游贡献者

**[ACDevkit and the Kerosene contributors](https://github.com/ACDevkit/Kerosene/tree/v0.11.1-alpha)** created the original trainer, wardrobe, UI, settings, key bindings and body-shape infrastructure. This unofficial build extends their work. The [original credits](licenses/Kerosene-Credits.md) preserve the contributor list, translations, reports, ideas and research acknowledgements from the pinned release.

**感谢 ACDevkit 和 Kerosene 全体贡献者。** 原版修改器、衣柜、菜单、按键绑定、设定及角色骨骼处理基础来自他们。完整的代码贡献者、翻译、问题反馈者和研究鸣谢保留在[原作鸣谢](licenses/Kerosene-Credits.md)中。

- **[letilav0 and the VISE contributors](https://github.com/letilav0/VISE/tree/2f4381534b6f142341bb7283e406e90b96cc3905)** provide the API and SDK header used by the optional Photo Mode helper. [VISE license](licenses/VISE.txt) · 感谢 VISE 团队提供拍照插件使用的接口和开发工具。
- [ViceHook](https://github.com/0x000NULL/vicehook) and [ACDevkit’s larp-support branch](https://github.com/ACDevkit/vicehook/tree/larp-support) provide the SDK and runtime interface used by Kerosene.
- [ScriptHook VI GTA VI NativeDB](https://github.com/modpapi/scripthook-vi), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). ViceHook adapts names and signatures into its SDK. The integration uses those wrappers unchanged. [ViceHook notice](licenses/ViceHook-NOTICE.md)
- The Kerosene body-shape source credits [Modmee Character Editor](https://github.com/Modmee/modmee-character-editor), **KLVS and Z-ROX**, SixNG by **holdmysocks**, and OpenVI by **TheoBIET** for methods, research and names.
- **xuanwoa** and **wangziyi12939** contributed the upstream translation system, Chinese language work and CJK text wrapping. The original credits cover other languages and contributors.
- Development began on **Vodka** for Windows and continued on **Darner**. Its maintainers and the upstream authors are independent of this unofficial project.

## Inspiration and thanks / 灵感与致谢

- **[@betta_rdr2](https://gtafits.com/outfit/1605464018)** shared the ’90s Preppy look that inspired the first fit tests. [Original post](https://x.com/betta_rdr2/status/2126253730743894518) · 感谢这位玩家分享杰森的造型，也谢谢 GTAFits 收录这套穿搭。
- **[skuza and the Vodka team](https://github.com/skuza-oss/vodka)** made the launcher used for PC testing. 感谢制作这款漂亮又好用的启动器。
- **[OpenAI](https://openai.com/chatgpt/)** made ChatGPT, the AI programming assistant credited here as Iris. 感谢 OpenAI 和 ChatGPT 在编程和调试中提供的帮助。

## Distribution notices / 分发声明

[License for this build](LICENSE) · [Original Kerosene license](licenses/Kerosene-LICENSE.txt) · [ViceHook license](licenses/ViceHook-LICENSE.txt) · [Upstream third-party notices](licenses/THIRD-PARTY.txt) · [SDL3 license](licenses/SDL3-LICENSE.txt)

The upstream notices describe their full distribution. This add-on release ships the modified Kerosene plugin, the optional Shades Up Photo helper and a local installer. The loader binaries, game data and upstream resource bundle are supplied separately. The references to GTA VI and related marks identify compatibility. This independent project has no affiliation with Rockstar Games or Take-Two Interactive.

上游声明涵盖原作整包。本发布包提供修改过的 Kerosene 插件、可选的拍照辅助插件和本地安装器，加载器、游戏数据和原版资源需另行准备。项目与 Rockstar Games、Take-Two Interactive 及上游团队无隶属或官方合作关系。
