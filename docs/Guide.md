# Shades Up · Installation and controls

**Windows x64 PC · Story Mode · 0.1.0-beta.1**  
[Project home by JokerXue](../README.md) · [简体中文](Guide.zh-CN.md)

## Install on a Windows x64 PC

1. Get [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha). Use **Kerosene-0.11.1-alpha-larp.zip** for Vodka. Follow the original setup instructions. Confirm **F4** opens Kerosene, then close the game.
2. From **Releases** on the Shades Up project, download **Shades-Up-0.1.0-beta.1-Windows-PC.zip**. Extract the whole ZIP to a separate folder. GitHub’s source ZIP is for developers.
3. Open **ShadesUp.exe**. In the folder containing `vodka.exe`, select the existing `mods\Kerosene.asi`. When the checks pass, choose **Back up and install Shades Up**. Check the path before confirming.
4. Start the game. Put on glasses, remove hats or masks, close the menu and tap **Num 5** with Num Lock on. Give the gesture time to finish.

![English installer window](installer-en.png)

The installer checks the original plugin and ViceHook against the selected release. It replaces one plugin and keeps a verified backup beside it. It leaves saves, wardrobe items, settings and loader files in place. You need a writable installation folder. The installer and plugin are unsigned. Manual installation is described below.

## Controls and fit

| What you want | How to do it |
| --- | --- |
| Raise or lower your current pair | Num 5 while the menu is closed. A conflicting assignment takes priority. |
| Play without a number pad | Open **F4 → Player → Wardrobe** and choose **Raise or lower glasses** near the bottom. |
| Set the other character | Switch to them, wear the chosen pair and set its position once. |
| Keep the game’s automatic movement | Choose **Release glasses lock**. Your saved fits stay intact. |
| Change the starting fit | With glasses raised, select **Hairstyle fit** to switch between Close and Full for this hairstyle. |
| Fine-tune the frame | Use left and right to set height (−2 to +4 mm), forward offset (−3 to +8 mm) and tilt (−12° to +12°). |
| Start over for one hairstyle | Select **Reset this hairstyle**. |

Height and forward offset move in 0.5 mm steps. Tilt moves in 1° steps. A star marks a saved override. Fit is stored per character and hairstyle, so it carries over to a new pair. Each character remembers the last pair you set. After changing glasses, use the toggle to select the new pair.

The companion must be present and wearing the selected pair. Headgear, swimming, character changes, scripted looks and unsupported models can pause the effect. Appearance previews may take a moment to settle. Some frames can still clip with thick hair. Pressing the toggle does not equip or purchase glasses.

## Restore or install manually

- **Restore** by closing the game, opening the same tool, choosing the same file and confirming **Restore original Kerosene**. The original backup is `mods\Kerosene.asi.shadesup-original.bak`. The two optional preference files `shades_up_state.ini` and `shades_up_fit.ini` remain in `mods\Kerosene`.
- **Manual installation** is for the same verified base only. Compare the SHA-256 values below with `Get-FileHash` in PowerShell. Verify the new payload against the included `SHA256SUMS.txt`. Back up the original outside `mods`, then copy only `payload\Kerosene.asi` over `mods\Kerosene.asi`. Restore your own backup manually. Keep just one active copy.
- If a check fails, leave the current installation intact. A custom build, different loader or newer version needs its own integration. If the original backup is lost, recover the plugin from the exact upstream archive after preserving your current files. Restore the original before updating Kerosene. Upstream updates may replace the eyewear build.

| Official v0.11.1-alpha larp files | SHA-256 |
| --- | --- |
| `mods\Kerosene.asi` | `82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96` |
| `mods\ViceHook.dll` | `4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d` |

## Compatibility and testing

This release targets **Windows x64 with Vodka** running game data build **1.0.2.1**. Kerosene identifies that data as Xbox Series. Installation is PC only. Xbox consoles, PlayStation consoles, online play, other game builds and other hosts are unsupported here. Supply your own compatible game and runtime. This download contains no game, launcher, ViceHook binary or personal saves.

The development build was play-tested for both characters and companion retention. This clean public build has passed offline simulations and installer round trips. In-game verification of this exact build is pending. For a report, include the character, hairstyle, glasses, expected result and what happened. Crop screenshots to hide personal details.

[Release history](../CHANGELOG.md) · [Contributors and notices](../CREDITS.md) · [License](../LICENSE)
