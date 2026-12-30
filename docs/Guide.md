# Shades Up · Installation and controls

**Windows x64 PC · Story Mode · 0.1.0-beta.5 · Pre-release · 2026-12-30**

[Project home by JokerXue](../README.md) · [简体中文](Guide.zh-CN.md)

<a id="upgrade-from-beta-1"></a>

## Upgrade from Beta 1–4

1. Close the game. Download [the Beta 5 Windows PC ZIP](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.5) and extract it into a new folder outside the game directory.
2. If you used the installer, run the new `ShadesUp.exe`. Select your existing `native\plugins\Kerosene.asi` on Darner or `mods\Kerosene.asi` on Vodka and choose **Update Shades Up**. Setup keeps the original Kerosene backup, shortcuts and saved fits. It also checks and updates a Photo Mode helper installed by the same tool.
3. If you installed manually, keep the original Kerosene backup and a copy of your current plugins. Verify the new files against `SHA256SUMS.txt`. Copy `payload\Kerosene.asi` to the location in step 2. With VISE, copy `payload\ShadesUpPhoto.asi` to `native\plugins` on Darner or `plugins` on Vodka. Leave the adjacent `Kerosene` settings folder in place.
4. If setup reports a conflict, [check your backup and helper files](#restore-or-install-manually) before continuing. Restart the game after the update.

## Install on a Windows x64 PC

1. Use the **larp** build of [Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha). Confirm **F4** opens the menu, then close the game.
   - **Darner** requires [VISE Runner 1.1.0](https://github.com/letilav0/VISE). Use its `ViceHook.dll`, `vise_core.dll` and `xinput1_4.dll` together in `native`. The existing `Kerosene.asi` and `Kerosene` data folder belong in `native\plugins`. Do not mix in the old ViceHook.
   - **Vodka** uses the original larp `mods` directory, including the ViceHook bundled with it.
2. From [Beta 5](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.5), download **Shades-Up-0.1.0-beta.5-Windows-PC.zip**. Extract the whole ZIP to a separate folder. GitHub’s source ZIP is for developers.
3. Open **ShadesUp.exe** and select `native\plugins\Kerosene.asi` for Darner or `mods\Kerosene.asi` for Vodka. Check the path and choose **Back up and install Shades Up**.
4. Start the game. Put on glasses, remove hats or masks, close the menu and tap **Num 5** with Num Lock on. Give the gesture time to finish.

![English installer window](installer-en.png)

The installer checks the original plugin and ViceHook against the selected release. It backs up `Kerosene.asi` before replacing it. It leaves saves, wardrobe items, settings and loader files in place. You need a writable installation folder. The installer and both plugins are unsigned. Manual installation is described below.

## Shortcuts

**No numpad?** Open **F4 → Player → Wardrobe** and press Enter on **Raise or lower glasses**. To set a shortcut, first choose **Settings → Key Bindings → Add Binding**, then select that same wardrobe row and press Enter. Try **Ctrl + 5** on the top row if free, or hold one controller button and press another. Close the menu to use your shortcut.

The top-row 5 alone has no default assignment in Shades Up. Pick a combination that leaves your usual game controls free.

## Hand gesture

With your glasses on, stand still with your hands free. Close the menu and tap **Num 5** once. The left middle finger reaches for the bridge and guides it up or down. Allow about 1.7 seconds for the hand to drop. To skip the motion for this session, turn off **F4 → Player → Wardrobe → Hand gesture**.

Once you’ve set the position, the game’s own glasses animations no longer release the lock. If one interrupts a gesture you started, Shades Up still lets the game take over and keeps your last confirmed position. Wait for the animation to finish, then tap again if needed. When shooting, fighting, using a phone or missing reliable finger positions, the frames may move without a reach. Expect occasional gaps or clipping with some frames, camera angles, hairstyles and sleeves.

## Taking a photo

1. Darner setup adds `native\plugins\ShadesUpPhoto.asi`. On Vodka, setup adds `plugins\ShadesUpPhoto.asi` if it finds `vise_core.dll` beside `vodka.exe`. VISE itself is separate.
2. Restart the game after setup. Set your glasses in normal play, let the hand drop and wait about two seconds. Open the built-in Photo Mode and move the camera. The helper uses the paused game clock to hold an already confirmed position, including when a cinematic camera is active. It does not add a new camera or change graphics settings.
3. On Vodka, if you installed without VISE, the regular controls work but the glasses may drop during a photo. To add support later, close the game, restore the original with this tool and reinstall after setting up a compatible VISE runtime.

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

When loading a saved raised position, Shades Up prepares the glasses in stages only while the screen is black. If `shades_up_native_fit.ini` already exists, the mod can read a matching entry for where the glasses rest on the nose. This optional file isn’t bundled with the ZIP. Shades Up doesn’t create or change it.

## Camera changes and animations

The mod checks that each character is wearing their selected pair. It checks again after the game updates an animation, including in cinematic cameras, cutscenes and scripted actions such as returning home. If a temporary outfit still includes those glasses, changing the outfit alone no longer releases the lock. The mod can correct the frame without playing the hand gesture.

A companion must be present. Hats, masks, an unrecognized model or a missing frame can interrupt the effect. Give the character a moment to load after a switch. Some glasses can still clip with thick hair. The mod never purchases or equips glasses.

## Restore or install manually

**Returning to an older beta?** Restore stock Kerosene with the Beta 5 installer first. Then run the [Beta 4 installer](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.4) on Darner or Vodka. The [Beta 3 installer](https://github.com/bunniejin-joker/shades-up/releases/tag/v0.1.0-beta.3) is for Vodka only.

- **Restore** by closing the game, selecting the same file and choosing **Restore original Kerosene**. The backup `Kerosene.asi.shadesup-original.bak` sits beside the plugin. Settings stay in the adjacent `Kerosene` directory. Only a verified helper added by this installer is removed.
- **Manual install** requires the same verified versions. Back up the original files outside the game folder and check the original files and the included `SHA256SUMS.txt`. Replace the file from step 3 with `payload\Kerosene.asi`. With VISE, install `payload\ShadesUpPhoto.asi` at the location listed under Photo Mode. For a manual restore, remove only the helper you added and restore your own backup.
- **Photo file conflict**. Keep any existing helper and installation record safe. If you installed a helper manually, move that file outside the game folder before setup. If you changed an installer-managed helper, keep a copy and restore the matching file from your original ZIP before using the restore button.
- If a check fails, leave the current installation intact. A custom build, different loader or newer version needs its own integration. If the original backup is lost, recover the plugin from the exact upstream archive after preserving your current files. Restore the original before updating Kerosene. Upstream updates may replace the eyewear build.

| Official v0.11.1-alpha larp files | SHA-256 |
| --- | --- |
| `mods\Kerosene.asi` | `82d0867d6cdcd1159420a314413d791ef3d80d7fd8646936187b7720dddf3c96` |
| `mods\ViceHook.dll` | `4fa021162840195c2d236ed8d4b51ef4c15ebc7535c9cc59bfa8d952b17e207d` |

## Compatibility and testing

This release targets **Windows x64 with Darner or Vodka** running game data build **1.0.2.1**. Kerosene identifies that data as Xbox Series. Installation is PC only. Xbox consoles, PlayStation consoles, online play, other game builds and other hosts are unsupported here. Supply your own compatible game and runtime. This download contains no game, launcher, ViceHook or VISE runtime, or personal saves.

JokerXue tested both characters, the nearby companion and Jason’s black Square Shades in earlier development builds. Jason’s glasses also stayed raised during and after a Photo Mode shot.

The public Beta 5 ZIP still needs in-game testing. Individual frames and scenes may behave differently.

For a report, include the character, hairstyle, glasses, camera mode or animation, expected result and what happened. Crop screenshots to hide personal details.

[Release history](../CHANGELOG.md) · [Contributors and notices](../CREDITS.md) · [License](../LICENSE)
