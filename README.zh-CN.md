# Shades Up · 一键推眼镜
**JokerXue 制作的 GTA VI 模组** · 仅限 Windows PC · 单人剧情 · [English](README.md)

按一下**小键盘 5**，把眼镜推上额头。再按一下，放回鼻梁。杰森和露西娅各自记住自己的戴法，切换主角后，站在旁边的那位也会保持原来的位置。

[安装与操作指南](docs/Guide.zh-CN.md) · [版本下载](https://github.com/bunniejin-joker/shades-up/releases) · [完整鸣谢](CREDITS.md)

<p align="center">
  <img src="docs/jason-shades-up.png" width="460" alt="杰森身穿米白色细条纹西装，飞行员墨镜架在向后梳起的头发上">
  <br>
  <em>游戏摄影 · JokerXue</em>
</p>

## 快速上手

1. 在 **Vodka** 上安装 [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha) 的 **larp** 包。确认 F4 能打开菜单，然后退出游戏。
2. 完整解压带 **Windows-PC** 的发布包。双击 `ShadesUp.exe`，选中原有的 `mods\Kerosene.asi`，点击「备份并安装」。还原时也用这个工具。
3. 戴好眼镜、摘下帽子、关掉菜单，开启 Num Lock 后按**小键盘 5**。也可以打开 **F4 → 玩家 → 衣柜**，在底部切换位置，按发型微调高度、前移和倾角。

**没有小键盘？** 在衣柜选「眼镜上下切换」按 Enter，或[自定义键盘、手柄快捷键](docs/Guide.zh-CN.md#快捷键)。

**拍照模式** · 已装 [VISE](https://github.com/letilav0/VISE) 时，安装器会加一个小插件，让眼镜在游戏暂停拍照时保持原位。先等推镜动作完成，再进拍照模式。没有 VISE 也能正常推镜。

这个非官方测试版替换 Kerosene 插件并保留原版菜单，适用于 Windows x64 上的 **1.0.2.1** 游戏数据。不支持主机或线上模式。[详细指南](docs/Guide.zh-CN.md)里有手动安装方法、使用限制和测试进度。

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
