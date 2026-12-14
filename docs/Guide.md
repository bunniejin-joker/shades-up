# Shades Up · Installation and controls

**Windows x64 PC · Story Mode · 0.1.0-beta.1**  
[Project home by JokerXue](../README.md) · [简体中文](Guide.zh-CN.md)

## Install on a Windows x64 PC

1. Get [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha). Use **Kerosene-0.11.1-alpha-larp.zip** for Vodka. Follow the original setup instructions. Confirm **F4** opens Kerosene, then close the game.
2. From **Releases** on the Shades Up project, download **Shades-Up-0.1.0-beta.1-Windows-PC.zip**. Extract the whole ZIP to a separate folder. GitHub’s source ZIP is for developers.
3. Open **ShadesUp.exe**. In the folder containing `vodka.exe`, select the existing `mods\Kerosene.asi`. When the checks pass, choose **Back up and install Shades Up**. Check the path before confirming.
4. Start the game. Put on glasses, remove hats or masks, close the menu and tap **Num 5** with Num Lock on. Give the gesture time to finish.

![English installer window](installer-en.png)

The installer checks the original plugin and ViceHook against the selected release. It backs up `mods\Kerosene.asi` before replacing it. If it recognizes the earlier beta.1 package and its original backup, choose **Update Shades Up** to keep that backup. It leaves saves, wardrobe items, settings and loader files in place. You need a writable installation folder. The installer and both plugins are unsigned. Manual installation is described below.

## Shortcuts

**No numpad?** Open **F4 → Player → Wardrobe** and press Enter on **Raise or lower glasses**. To set a shortcut, first choose **Settings → Key Bindings → Add Binding**, then select that same wardrobe row and press Enter. Try **Ctrl + 5** on the top row if free, or hold one controller button and press another. Close the menu to use your shortcut.

The top-row 5 alone has no default assignment in Shades Up. Pick a combination that leaves your usual game controls free.

## Taking a photo

1. The fix uses [VISE](https://github.com/letilav0/VISE). Development used VISE Runner 0.5.0 with the 1.1 API. If setup finds `vise_core.dll` beside `vodka.exe`, it offers to add `plugins\ShadesUpPhoto.asi`. The loader itself is separate. A file check alone cannot verify that VISE is running.
2. Restart the game after setup. Set your glasses in normal play, let the hand drop and wait about two seconds. Open the built-in Photo Mode and move the camera. The helper uses the paused game clock to hold an already confirmed position. It does not add a new camera or change graphics settings.
3. If you installed without VISE, the regular controls work but the glasses may drop during a photo. To add support later, close the game, restore the original with this tool and reinstall after setting up a compatible VISE runtime.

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

- **Restore** by closing the game, opening the same tool, choosing the same file and confirming **Restore original Kerosene**. The original backup is `mods\Kerosene.asi.shadesup-original.bak`. The two optional preference files `shades_up_state.ini` and `shades_up_fit.ini` remain in `mods\Kerosene`. Setup also removes its own photo helper if the file still matches the installation record (`mods\Kerosene.asi.shadesup-photo.sha256`). It leaves other plugins alone.
- **Manual installation** is for the same verified base only. Compare the SHA-256 values below with `Get-FileHash` in PowerShell. Verify the new payload against the included `SHA256SUMS.txt`. Back up the original outside `mods`, then copy `payload\Kerosene.asi` over `mods\Kerosene.asi`. With VISE, also copy `payload\ShadesUpPhoto.asi` to `plugins\ShadesUpPhoto.asi` next to the game’s `mods` directory. Never put the helper in `mods`. For a manual restore, remove only the helper you added and restore your own backup.
- **Photo file conflict**. Keep any existing helper and installation record safe. If you installed a helper manually, move that file outside the game folder before setup. If you changed an installer-managed helper, keep a copy and restore the matching file from your original ZIP before using the restore button.
- If a check fails, leave the current installation intact. A custom build, different loader or newer version needs its own integration. If the original backup is lost, recover the plugin from the exact upstream archive after preserving your current files. Restore the original before updating Kerosene. Upstream updates may replace the eyewear build.

| Official v0.11.1-alpha larp files | SHA-256 |
| --- | --- |
| `mods\Kerosene.asi` | `82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96` |
| `mods\ViceHook.dll` | `4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d` |

## Compatibility and testing

This release targets **Windows x64 with Vodka** running game data build **1.0.2.1**. Kerosene identifies that data as Xbox Series. Installation is PC only. Xbox consoles, PlayStation consoles, online play, other game builds and other hosts are unsupported here. Supply your own compatible game and runtime. This download contains no game, launcher, ViceHook or VISE runtime, or personal saves.

JokerXue tested both characters and companion retention in the development build. In Photo Mode, JokerXue confirmed that Jason’s glasses stayed raised during the shot and after exiting. Photo Mode with Lucia and a nearby companion has only been simulated. This distribution build passed offline simulations and installer round trips. In-game verification of this exact build is pending. For a report, include the character, hairstyle, glasses, expected result and what happened. Crop screenshots to hide personal details.

[Release history](../CHANGELOG.md) · [Contributors and notices](../CREDITS.md) · [License](../LICENSE)
