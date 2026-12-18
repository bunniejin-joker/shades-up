# Shades Up — 在 GTA 6 里让墨镜一直架在头上

**JokerXue 制作** · 仅限 Windows PC · GTA VI 单人剧情 · [English](README.md)

喜欢杰森和露西娅把墨镜推到额头上的样子？装好 Shades Up 后，在户外也能按一下**小键盘 5** 把墨镜推上去，再按一下放回鼻梁。两人各自记住自己的戴法，切换主角后，站在旁边的那位也会保持原位。

[**下载 Windows 版 Beta 3**](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) · [中文官网](https://bunniejin-joker.github.io/shades-up/zh/) · [安装与还原](docs/Guide.zh-CN.md) · [常见问题](#常见问题) · [完整鸣谢](CREDITS.md)

> **安装前请确认**　这是免费、非官方的单人剧情模组，适用于 Windows x64 上的 **Vodka**、**1.0.2.1** 游戏数据和 **Kerosene v0.11.1-alpha** 的 larp 包。安装时会替换 Kerosene 插件。PS5、Xbox 主机和线上模式均不支持。

<p align="center">
  <img src="docs/jason-shades-up.png" width="460" alt="杰森身穿米白色细条纹西装，飞行员墨镜架在向后梳起的头发上">
  <br>
  <em>游戏摄影 · JokerXue</em>
</p>

## Beta 3 更新了什么

- **重做左手推镜动作。** 食指指腹对准镜框，手腕转动时其余手指逐渐收拢，推好后再放下手。整段约 1.7 秒。
- **避免两个动作叠在一起。** 游戏自己摘戴眼镜时，模组会暂停手势并保留上次确认的位置。射击或近战中也不会强行抬手。
- **只想切换位置？** 在 **F4 → 玩家 → 衣柜 → 推镜手势** 关掉本局抬手动作即可。[完整更新记录](CHANGELOG.md)

**从 Beta 1 或 2 升级？** 退出游戏，解压新版 Windows 压缩包，打开里面的 `ShadesUp.exe`，选中 `mods\Kerosene.asi`，按提示点「更新 Shades Up」。原版备份和个人设置都会保留。[手动升级与拍照插件说明](docs/Guide.zh-CN.md#从-beta-1-升级)

## 快速上手

1. 在 Vodka 上安装 [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha) 的 **larp** 包。按 **F4** 确认能打开菜单，然后退出游戏。
2. 将 `Shades-Up-0.1.0-beta.3-Windows-PC.zip` 完整解压到游戏目录以外。双击 `ShadesUp.exe`，在 `vodka.exe` 所在目录选中 `mods\Kerosene.asi`，点「备份并安装 Shades Up」。日后想还原原版，退出游戏后再运行同一工具即可。
3. 戴好眼镜，摘下帽子或面具，关掉菜单。开启 Num Lock，按一次**小键盘 5**，等抬手动作完成。

安装器和插件均未签名。[下载页](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3)附有 SHA-256 校验文件，也可以按[手动安装说明](docs/Guide.zh-CN.md#还原与手动安装)操作。

## 常见问题

### PS5 或 Xbox 能让杰森在户外一直把墨镜架在头上吗？

Shades Up 只支持 Windows PC，无法给主机版添加快捷键。在兼容的电脑上，站在户外就能推镜，不用进屋等角色自己抬手。

### 没有小键盘怎么办？手柄能用吗？

打开 **F4 → 玩家 → 衣柜**，在底部选「眼镜上下切换」按 Enter。自定义快捷键时，先选「设置 → 按键绑定 → 添加绑定」，再到衣柜选中这一行并按 Enter。按一组空闲的键盘快捷键，或按住一个手柄键再按另一个。关菜单后即可使用。

### 切到露西娅，杰森的眼镜会掉回鼻梁吗？

给两人各设置一次。附近的同伴戴着选好的那副眼镜时，会保持自己的位置。换了另一副，模组会先不动它。戴回原来那副就会恢复，想改选新眼镜时再按一次切换键。帽子或面具可能让效果暂停。想交还给游戏自动控制，在衣柜选「恢复游戏自动推拉眼镜」。

### 眼镜埋进头发，或者悬空了，怎么调？

把眼镜推上去，在衣柜底部的「当前发型档位」先选贴头或厚发，再调高度（−2 至 +4 毫米）、前移（−3 至 +8 毫米）和倾角（−12° 至 +12°）。数值按角色和发型分别保存，换镜框后也会沿用。少数组合仍可能穿模。

### 进入游戏自带的拍照模式后还能保持吗？

需要兼容的 [VISE](https://github.com/letilav0/VISE)。安装器检测到 `vise_core.dll` 时，会提示一并安装 `plugins\ShadesUpPhoto.asi`。重新启动游戏，推镜后等角色放下手，再等约两秒进入拍照模式。没有 VISE 也能正常推镜。

JokerXue 已在开发版实测杰森的黑色方形墨镜，也确认过拍照时和退出后的抬镜效果。Beta 3 已通过动作模拟与安装升级测试，公开安装包仍待单独实机复测。[查看测试范围与已知限制](docs/Guide.zh-CN.md#平台和测试范围)

## 我的实测电脑

这是我开发时使用的电脑。这个模组的最低硬件要求尚未测定。

| 项目 | 配置 |
| --- | --- |
| 处理器 | AMD Ryzen 7 9800X3D · 8 核 16 线程 |
| 主板 | 技嘉 X870 GAMING X WIFI7 · BIOS F4a |
| 内存 | 芝奇 G.SKILL 32 GB（16 GB × 2）DDR5-6000 · F5-6000J3636F16G |
| 显卡 | [NVIDIA GeForce RTX 5090](https://www.nvidia.com/en-us/geforce/graphics-cards/50-series/rtx-5090.html) · 32 GB GDDR7 · 驱动 621.47 |
| 系统盘 | 三星 990 PRO 2 TB NVMe |
| 游戏盘 | 梵想 Fanxiang S880 4 TB NVMe |
| 显示器 | [三星 Odyssey OLED G8 G80SD](https://www.samsung.com/us/monitors/gaming/odyssey-oled-g8-g80sd-32-inch-240hz-oled-uhd-ls32dg800snxza/) · 32 英寸 · 3840 × 2160 · 最高 240 Hz |
| 手柄 | 索尼 DualSense，USB 有线连接 |
| 操作系统 | Windows 11 企业版 26H2 x64 · 26300.9974 |
| 开发环境 | 自定义版 Vodka 0.7.0 · Kerosene 0.11.1-alpha · ViceHook 0.3.4 · VISE Runner 0.5.0 |
| 游戏设置 | 4K HDR10 · DLSS 超高质量（2960 × 1664 → 3840 × 2160）· DLSS 2 倍帧生成 · 帧率选项设为 60 FPS |

## 为什么会做这个 Mod

首先要谢谢 **ACDevkit 和所有参与 [Kerosene](https://github.com/ACDevkit/Kerosene) 的人**。没有你们做好的基础，我根本不知道该从哪儿开始。

我在 PS5 上玩 GTA VI 的时候，就特别喜欢角色把墨镜推到额头上的样子。可惜 Rockstar 没给我一个按键，让我想什么时候把眼镜留在上面都行。后来看到 [@betta_rdr2 在 GTAFits 分享的这套穿搭](https://gtafits.com/outfit/1605464018)，「90 年代学院」配黑色 Polo 衫，墨镜往头发上一架。这个杰森简直神中神。谢谢你分享这套造型。

再后来，我想试试在「电脑」上玩 GTA VI。谢谢 **skuza 和 [Vodka](https://github.com/skuza-oss/vodka) 团队**，启动器做得这么漂亮，游戏也跑得很顺，我才有闲心花好几个晚上折腾一副墨镜。

好不容易把「90 年代学院」调得刚刚好，我换了个贴头辫，眼镜就浮在空中了。于是最初想要的那一个按键，又多了按发型记住位置的功能。

我只是个爱玩游戏的普通人。也要谢谢 **OpenAI**，没有 ChatGPT，我做不出这个 Mod。这次陪我一起写代码的 AI，给自己取了个名字叫 **Iris**。

—— **JokerXue**
