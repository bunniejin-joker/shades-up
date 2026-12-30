# Shades Up · 安装与操作

**Windows x64 PC · 单人剧情 · 0.1.0-beta.5 · 预发布版 · 2026-12-30**

[JokerXue 的项目介绍](../README.zh-CN.md) · [English](Guide.md)

<a id="从-beta-1-升级"></a>

## 从 Beta 1–4 升级

1. 退出游戏。从 [Beta 5 下载页](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.5)获取 Windows PC 压缩包，完整解压到游戏目录以外的新文件夹。
2. 如果之前用的是安装器，打开新版 `ShadesUp.exe`，选中原来的插件。Darner 选 `native\plugins\Kerosene.asi`，Vodka 选 `mods\Kerosene.asi`，再点「更新 Shades Up」。安装器会保留原版 Kerosene 备份、键位和发型微调，检查并更新之前由安装器添加的拍照插件。
3. 如果是手动安装，保留原版 Kerosene 备份，另存一份现有插件。按 `SHA256SUMS.txt` 核对新版文件，再用 `payload\Kerosene.asi` 替换第 2 步对应的插件。有 VISE 时还要把 `payload\ShadesUpPhoto.asi` 复制到 Darner 的 `native\plugins` 或 Vodka 的 `plugins`。保留原插件旁 `Kerosene` 目录里的个人设置。
4. 安装器如提示文件冲突，请先[核对原版备份和拍照插件](#还原与手动安装)。更新完成后重新启动游戏。

## 安装

1. 准备好 [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha) 的 larp 版，确认 **F4** 能打开菜单，然后退出游戏。
   - **Darner** 需要 [VISE Runner 1.1.0](https://github.com/letilav0/VISE)。`ViceHook.dll`、`vise_core.dll` 和 `xinput1_4.dll` 由同一版 VISE 提供，位于 `native`。`Kerosene.asi` 与 `Kerosene` 资源目录位于 `native\plugins`。不要混用旧版 ViceHook。
   - **Vodka** 使用原版 larp 包的 `mods` 目录，包括其中的 ViceHook。
2. 从 [Beta 5 下载页](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.5)下载 **Shades-Up-0.1.0-beta.5-Windows-PC.zip**，完整解压到单独的文件夹。GitHub 的 Source code 压缩包供开发者使用。
3. 打开 **ShadesUp.exe**。Darner 选 `native\plugins\Kerosene.asi`，Vodka 选 `mods\Kerosene.asi`。核对路径后点「备份并安装 Shades Up」。
4. 打开游戏，戴好眼镜，摘下帽子或面具，关掉菜单。开启 Num Lock，按一次**小键盘 5**，等动作完成。

![中文版安装器](installer-zh.png)

安装器会核对原版插件和 ViceHook，备份并替换 `Kerosene.asi`。游戏存档、衣柜、设置和加载器文件都留在原地。安装目录需要有写入权限。安装器和插件均未做数字签名，也可以按下方说明手动安装。

## 快捷键

**没有小键盘？** 打开 **F4 → 玩家 → 衣柜**，选「眼镜上下切换」按 Enter。想设置快捷键，先选 **设置 → 按键绑定 → 添加绑定**，再到衣柜选中这一行，按 Enter 后按一个空闲组合键，例如 **Ctrl＋主键盘 5**，也可以按住一个手柄键再按另一个。关菜单后使用。

主键盘上排的 5 默认没有绑定推镜。选键时请避开自己常用的游戏操作。

## 推镜手势

让角色空手站好，戴上眼镜，关掉菜单后按一次 **小键盘 5**。左手会抬到镜框旁，中指抵住镜桥，带动镜框上推或拉下，约 1.7 秒后放下手。想在本局省略动作，可以关闭 **F4 → 玩家 → 衣柜 → 推镜手势**。

眼镜位置确认后，游戏自带的摘戴动画不再解除锁定。如果这段动画打断了你手动触发的推镜动作，模组仍会让游戏接手，保留上次确认的位置。等动画结束后，眼镜还在原位的话，再按一次即可。射击、近战、拿手机或无法可靠定位手指时，可能只会切换眼镜位置。不同镜框、视角、发型和衣袖仍可能出现间隙或穿模。

## 在游戏里拍照

1. Darner 安装时会同时添加 `native\plugins\ShadesUpPhoto.asi`。在 Vodka 上，如果 `vodka.exe` 旁有 `vise_core.dll`，安装器就会添加 `plugins\ShadesUpPhoto.asi`。VISE 需另行准备。
2. 安装后重新启动游戏。在正常游玩时调好镜架，等角色放下手，再等约两秒，进入游戏自带的拍照模式移动镜头。插件会根据游戏时间是否暂停来保持已确认的镜架位置，也支持电影镜头下的暂停。它不会新增相机或修改画质。
3. 仅限 Vodka。没有 VISE 也能推镜，拍照时眼镜可能落回鼻梁。以后要补装，可以先退出游戏，用安装器还原原版，准备好兼容的 VISE，再运行安装器安装。

## 让眼镜贴合发型

| 想做什么 | 操作 |
| --- | --- |
| 上下切换 | 关闭菜单后按小键盘 5。已有的冲突键位优先。 |
| 没有小键盘 | 打开 **F4 → 玩家 → 衣柜**，拉到底部，选「眼镜上下切换」。 |
| 两人保持不同位置 | 分别操控两位主角，各自戴好眼镜并设定一次。 |
| 交还给游戏自动控制 | 选择「恢复游戏自动推拉眼镜」，发型微调会保留。 |
| 改变发型档位 | 推起眼镜后，选「当前发型档位」，在贴头和厚发之间切换。 |
| 调整眼镜 | 用左右键调高度 −2 至 +4 毫米、前移 −3 至 +8 毫米、倾角 −12° 至 +12°。 |
| 撤销这款发型的微调 | 选择「恢复此发型默认」。 |

高度和前移每格 0.5 毫米，倾角每格 1°。带星号代表这款发型有独立设置。同一角色换眼镜以后仍沿用当前发型的微调。每位主角只记住最近一次设定的那副眼镜。换另一副时模组不会动它，戴回原来那副就会恢复。如果想改选新眼镜，戴好后按一次切换键。

加载时，如果之前记住的是推起状态，模组只在黑屏期间分步预热。若已有 `shades_up_native_fit.ini`，模组可读取其中匹配的鼻梁位置。这个缓存文件并非必需，安装包不附带，模组也不会创建或修改它。

## 镜头和动作切换

进入电影镜头、剧情过场或回家等脚本动画时，模组会核对每位主角实际戴着的眼镜，在动画更新后再次检查镜架。如果临时套装里还是选好的那副眼镜，换套装本身不会再解除锁定。修正时只调整镜架，无需角色重新抬手。

同伴需要在场。帽子、面具、无法识别的模型或暂时读不到的镜架可能让效果中断。切换角色后，请稍等造型加载完成。少数发型与镜框的组合仍可能穿模。模组不会替角色购买或佩戴眼镜。

## 还原与手动安装

**想退回旧版？** 先用 Beta 5 安装器还原原版 Kerosene，再运行 [Beta 4 安装器](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.4)。Darner 和 Vodka 都支持 Beta 4。[Beta 3 安装器](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3)仅支持 Vodka。

- **自动还原**。退出游戏，用同一安装器选同一个插件并点「还原原版 Kerosene」。备份 `Kerosene.asi.shadesup-original.bak` 在原插件旁。设置留在相邻的 `Kerosene` 目录中。安装器只移除本工具安装且校验一致的拍照插件。
- **手动安装**。仅适用于前述相同版本。先将原有插件备份到游戏外，核对原版文件及包内 `SHA256SUMS.txt`。把 `payload\Kerosene.asi` 放到第 3 步的对应位置。有 VISE 时将 `payload\ShadesUpPhoto.asi` 放到上方列出的拍照插件位置。手动还原时只移走自己添加的插件，再恢复原始备份。
- 如遇拍照文件冲突，请保存好现有文件和安装记录。手动安装过拍照插件的，可以先把它移到游戏目录以外。若修改过安装器添加的插件，先另存一份，再从当时的安装包取回对应文件，放回原处后再点还原。
- 遇到校验失败时，请保留现状。其他版本、定制版或不同加载器需要另行适配。若备份遗失，先保留现有文件，再从对应原版压缩包中找回插件。更新 Kerosene 前先还原，直接更新可能覆盖眼镜功能。

| 原版 v0.11.1-alpha larp 文件 | SHA-256 |
| --- | --- |
| `mods\Kerosene.asi` | `82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96` |
| `mods\ViceHook.dll` | `4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d` |

## 平台和测试范围

仅面向 **Windows x64 PC 上的 Darner 或 Vodka 环境**，对应游戏数据版本 **1.0.2.1**。Kerosene 将这份数据标记为 Xbox Series，插件只能在电脑上安装。Xbox 和 PlayStation 主机、线上模式、其他游戏版本和其他运行环境均不在支持范围内。请自行准备兼容的游戏和运行环境。包内不含游戏、启动器、ViceHook 或 VISE 运行程序，也没有个人存档。

JokerXue 在早期开发版实测了双主角切换、同伴保持和杰森的黑色方形墨镜，也确认过杰森的眼镜在拍照时和退出拍照后都留在额头。

Beta 5 公开安装包仍待游戏内复测，各款镜架与各段剧情的表现可能有差异。

反馈时请附上角色、发型、眼镜款式、镜头或动画、预期效果和实际表现。截图记得遮挡个人信息。

[更新记录](../CHANGELOG.md) · [分工与鸣谢](../CREDITS.md) · [许可](../LICENSE)
