# Shades Up — Keep sunglasses on top of your head in GTA 6

**By JokerXue** · Windows PC only · GTA VI Story Mode · [简体中文](README.zh-CN.md)

Want Jason or Lucia to keep their sunglasses up when they walk outside? With Shades Up, press **Num 5** to push the glasses onto your head. Press it again to bring them back down. Each character remembers their own choice, even when you switch and they’re standing next to each other.

[**Download Beta 3 for Windows**](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) · [Website](https://bunniejin-joker.github.io/shades-up/) · [Install & restore](docs/Guide.md) · [FAQ](#faq) · [Credits](CREDITS.md)

> **Before you install** — This free, unofficial mod is for **Vodka on Windows x64** with game data **1.0.2.1** and **Kerosene v0.11.1-alpha** (larp package). It replaces the Kerosene plugin. PS5, Xbox consoles and online play are unsupported.

<p align="center">
  <img src="docs/jason-shades-up.png" width="460" alt="Jason in a cream pinstripe jacket with aviator sunglasses resting on his swept-back hair">
  <br>
  <em>Virtual photography by JokerXue</em>
</p>

## What’s new in Beta 3

- **A new left-hand gesture.** The index finger leads the reach to the frame. The wrist turns as the other fingers curl, then the arm eases back down. The full gesture takes about 1.7 seconds.
- **One gesture at a time.** If the game starts its own glasses animation, Shades Up yields and keeps your last confirmed position. Shooting or fighting suppresses the hand movement.
- **Prefer to skip the hand motion?** Switch off **F4 → Player → Wardrobe → Hand gesture** for the current session. [Full changes](CHANGELOG.md)

**Upgrading from Beta 1 or 2?** Close the game, extract the new Windows ZIP and open its `ShadesUp.exe`. Select `mods\Kerosene.asi` and choose **Update Shades Up** when offered. This keeps the original backup and your settings. [Manual upgrade and Photo Mode helper](docs/Guide.md#upgrade-from-beta-1)

## Quick start

1. Install the **larp** ZIP from [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha) on Vodka. Check that **F4** opens Kerosene, then exit the game.
2. Extract `Shades-Up-0.1.0-beta.3-Windows-PC.zip` outside the game folder. Open `ShadesUp.exe`, select `mods\Kerosene.asi` next to `vodka.exe` and choose **Back up and install Shades Up**. Close the game and use the same tool to restore the original later.
3. Wear glasses, take off any hat or mask and close the menu. Turn Num Lock on and press **Num 5**. Give the gesture time to finish.

The installer and plugins are unsigned. The [release page](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) includes a SHA-256 checksum. See the [manual installation guide](docs/Guide.md#restore-or-install-manually) if you prefer to copy the files yourself.

## FAQ

### Can I keep sunglasses up outdoors on PS5 or Xbox?

Shades Up runs on Windows PC only. It cannot add a shortcut to a console. On a compatible PC setup, you can raise the glasses outdoors without waiting for an indoor animation.

### How do I use Shades Up without a numpad?

Open **F4 → Player → Wardrobe** and press Enter on **Raise or lower glasses**. To assign your own shortcut, first choose **Settings → Key Bindings → Add Binding**, then select that wardrobe action. Press an unused key combination or hold one controller button and press another. Close the menu to use it.

### Will my glasses stay up when I switch between Jason and Lucia?

Set each character’s position once. A nearby companion keeps that choice while wearing the selected pair. Try another pair and the mod leaves it alone. Put the original pair back on to resume, or toggle the new pair to select it instead. Hats or masks can pause the effect. Choose **Release glasses lock** in the wardrobe to return control to the game.

### How can I stop the frames clipping into hair or floating above it?

Raise the glasses, then scroll to the bottom of **Wardrobe**. Choose **Close** or **Full** under **Hairstyle fit**. Adjust height (−2 to +4 mm), forward offset (−3 to +8 mm) and tilt (−12° to +12°). Each fit is saved by character and hairstyle, so it carries over to other frames. Some combinations may still clip.

### Do the glasses stay up in Photo Mode?

The optional helper needs [VISE](https://github.com/letilav0/VISE). When setup detects `vise_core.dll`, it offers to add `plugins\ShadesUpPhoto.asi`. Restart the game and let the gesture finish, then wait about two seconds before entering the built-in Photo Mode. Regular controls work without VISE.

JokerXue tested Jason’s black Square Shades in game and confirmed that his glasses stayed raised through Photo Mode in a development build. Beta 3 passed offline movement and upgrade tests. Testing the public ZIP in game is still pending. [Test scope and known limits](docs/Guide.md#compatibility-and-testing)

## My test PC

This is the setup I used while developing the mod. Minimum hardware requirements have not been established.

| Component | Configuration |
| --- | --- |
| CPU | AMD Ryzen 7 9800X3D · 8 cores / 16 threads |
| Motherboard | Gigabyte X870 GAMING X WIFI7 · BIOS F4a |
| Memory | G.SKILL 32 GB (2 × 16 GB) DDR5-6000 · F5-6000J3636F16G |
| Graphics | [NVIDIA GeForce RTX 5090](https://www.nvidia.com/en-us/geforce/graphics-cards/50-series/rtx-5090.html) · 32 GB GDDR7 · driver 621.47 |
| System SSD | Samsung 990 PRO 2 TB NVMe |
| Game SSD | Fanxiang S880 4 TB NVMe |
| Display | [Samsung Odyssey OLED G8 G80SD](https://www.samsung.com/us/monitors/gaming/odyssey-oled-g8-g80sd-32-inch-240hz-oled-uhd-ls32dg800snxza/) · 32″ · 3840 × 2160 · up to 240 Hz |
| Controller | Sony DualSense over USB |
| OS | Windows 11 Enterprise 26H2 x64 · build 26300.9974 |
| Development setup | Customized Vodka 0.7.0 · Kerosene 0.11.1-alpha · ViceHook 0.3.4 · VISE Runner 0.5.0 |
| In-game settings | 4K HDR10 · DLSS Ultra Quality (2960 × 1664 → 3840 × 2160) · 2× DLSS Frame Generation · 60 FPS setting |

## Why I made it

First, thank you to **ACDevkit and everyone behind [Kerosene](https://github.com/ACDevkit/Kerosene)**. Without your work, I wouldn’t have known where to start.

Back when I was playing GTA VI on PS5, I loved the way the characters would push their sunglasses up. I just wished Rockstar had given me a button to keep them there. Then I saw [@betta_rdr2’s outfit on GTAFits](https://gtafits.com/outfit/1605464018). That ’90s Preppy hair, the black polo, the shades resting on top. Jason looked ridiculously good. Thanks for sharing that look.

Later, I got curious about playing GTA VI on my “PC.” Huge thanks to **skuza and the [Vodka](https://github.com/skuza-oss/vodka) team**. You made a beautiful launcher, and the game ran smoothly enough that I could spend my evenings obsessing over a pair of sunglasses.

We got the frames sitting just right on that ’90s haircut. Then I tried cornrows and the glasses were floating. That’s how one little button turned into a fit you can save for each hairstyle.

I’m just someone who loves playing games. Thank you to **OpenAI** for ChatGPT. I couldn’t have made this without it. My AI coding partner on this project goes by **Iris**.

— **JokerXue**
