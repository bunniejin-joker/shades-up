# Shades Up · Installation and controls

**Windows x64 PC · Story Mode · 0.1.0-beta.3**

[Project home by JokerXue](../README.md) · [简体中文](Guide.zh-CN.md)

<a id="upgrade-from-beta-1"></a>

## Upgrade from Beta 1 or Beta 2

1. Close the game. Download [the Beta 3 Windows PC ZIP](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) and extract it into a new folder outside the game directory.
2. If you used the Beta 1 or Beta 2 installer, run the new `ShadesUp.exe`. Select the same `mods\Kerosene.asi` and choose **Update Shades Up**. Setup keeps the original Kerosene backup, shortcuts and saved fits. It also checks and updates a Photo Mode helper installed by the same tool. **Restore original Kerosene** takes you back to stock Kerosene.
3. If you installed manually, keep the original Kerosene backup and a copy of both existing plugins. Verify the new files against `SHA256SUMS.txt`. Replace `mods\Kerosene.asi` with `payload\Kerosene.asi`. With VISE, also replace `plugins\ShadesUpPhoto.asi` with `payload\ShadesUpPhoto.asi`. Leave the settings in `mods\Kerosene` in place.
4. Restart the game to load both plugins. If setup reports a conflict, [check your backup and helper files](#restore-or-install-manually) before continuing.

## Install on a Windows x64 PC

1. Get [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha). Use **Kerosene-0.11.1-alpha-larp.zip** for Vodka. Follow the original setup instructions. Confirm **F4** opens Kerosene, then close the game.
2. From [Beta 3](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3), download **Shades-Up-0.1.0-beta.3-Windows-PC.zip**. Extract the whole ZIP to a separate folder. GitHub’s source ZIP is for developers.
3. Open **ShadesUp.exe**. In the folder containing `vodka.exe`, select the existing `mods\Kerosene.asi`. When the checks pass, choose **Back up and install Shades Up**. Check the path before confirming.
4. Start the game. Put on glasses, remove hats or masks, close the menu and tap **Num 5** with Num Lock on. Give the gesture time to finish.

![English installer window](installer-en.png)

The installer checks the original plugin and ViceHook against the selected release. It backs up `mods\Kerosene.asi` before replacing it. It leaves saves, wardrobe items, settings and loader files in place. You need a writable installation folder. The installer and both plugins are unsigned. Manual installation is described below.

## Shortcuts

**No numpad?** Open **F4 → Player → Wardrobe** and press Enter on **Raise or lower glasses**. To set a shortcut, first choose **Settings → Key Bindings → Add Binding**, then select that same wardrobe row and press Enter. Try **Ctrl + 5** on the top row if free, or hold one controller button and press another. Close the menu to use your shortcut.

The top-row 5 alone has no default assignment in Shades Up. Pick a combination that leaves your usual game controls free.

## Hand gesture

With your glasses on, stand still with your hands free. Close the menu and tap **Num 5** once. The left index finger reaches for the frame and guides it up or down. Allow about 1.7 seconds for the hand to drop. To skip the motion for this session, turn off **F4 → Player → Wardrobe → Hand gesture**.

If the game starts its own glasses animation, let it finish. Shades Up keeps your last confirmed position. Tap once more if the glasses are still where they started. When shooting, fighting, using a phone or missing reliable finger positions, the frames may move without a reach. Expect occasional gaps or clipping with some frames, camera angles, hairstyles and sleeves.

## Taking a photo

1. The fix uses [VISE](https://github.com/letilav0/VISE). Development used VISE Runner 0.5.0 with the 1.1 API. If setup finds `vise_core.dll` beside `vodka.exe`, it offers to add `plugins\ShadesUpPhoto.asi`. The loader itself is separate. A file check alone cannot verify that VISE is running.
2. Restart the game after setup. Set your glasses in normal play, let the hand drop and wait about two seconds. Open the built-in Photo Mode and move the camera. The helper uses the paused game clock to hold an already confirmed position, including when a cinematic camera is active. It does not add a new camera or change graphics settings.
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

Height and forward offset move in 0.5 mm steps. Tilt moves in 1° steps. A star marks a saved override. Fit is stored per character and hairstyle, so it carries over to a new pair. Each character remembers the last pair you set. Switching frames leaves the new pair alone. Re-equip the remembered pair to resume, or toggle the new pair to select it.

## Camera changes and animations

The mod checks that each character is wearing their selected pair. It checks again after the game updates an animation, including in cinematic cameras, cutscenes and scripted actions such as returning home. If a temporary outfit still includes those glasses, changing the outfit alone no longer releases the lock. The mod can correct the frame without playing the hand gesture.

A companion must be present. Hats, masks, an unrecognized model or a missing frame can interrupt the effect. Give the character a moment to load after a switch. Some glasses can still clip with thick hair. The mod never purchases or equips glasses.

## Restore or install manually

**Want the previous gesture?** Use the Beta 3 installer to restore original Kerosene, then run the [Beta 2 installer](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.2).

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

JokerXue tested both characters, the nearby companion and Jason’s black Square Shades in development builds. Jason’s glasses also stayed raised during and after a Photo Mode shot.

Beta 3’s offline tests cover 584 catalog IDs and simulated camera, outfit and character transitions at 24, 30, 60, 120 and 165 Hz. Those tests check recognition and positioning logic. Individual frames and every story animation have yet to be checked in game. The public ZIP also needs its own in-game test.

For a report, include the character, hairstyle, glasses, camera mode or animation, expected result and what happened. Crop screenshots to hide personal details.

[Release history](../CHANGELOG.md) · [Contributors and notices](../CREDITS.md) · [License](../LICENSE)
