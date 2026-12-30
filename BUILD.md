# Building Shades Up

Windows PC only. The current prerelease is `0.1.0-beta.5`. This project builds a modified Kerosene plugin from the upstream source plus a focused integration patch. The repository carries new source, the patch, installer and offline tests. The optional Photo Mode helper uses the vendored [VISE 1.1 SDK header](bridge/sdk/vise.h) from [letilav0/VISE](https://github.com/letilav0/VISE/tree/2f4381534b6f142341bb7283e406e90b96cc3905) under the [MIT license](licenses/VISE.txt). This repository excludes the upstream game resources, loader binaries and any personal configuration.

## Prerequisites

- Windows x64, Visual Studio 2022 Build Tools with Desktop development with C++, MSBuild and Roslyn (tested with MSVC 19.43.34809), plus an installed .NET Framework 4.x runtime.
- Git for Windows and Python 3.11 or later. The Python scripts use the standard library.
- Download two files from [ACDevkit/Kerosene v0.11.1-alpha](https://github.com/ACDevkit/Kerosene/releases/tag/v0.11.1-alpha) into a separate folder. Keep both archives intact. The scripts never download code.

| Input | SHA-256 |
| --- | --- |
| [Source code ZIP](https://github.com/ACDevkit/Kerosene/archive/refs/tags/v0.11.1-alpha.zip) | `d3eecb0d957e95cc236952722909891db47bbb692b3fee11d9252256f2c8e8d9` |
| `Kerosene-0.11.1-alpha-larp.zip` | `8e30717aecf466633bc9ca058170e75a6cb30553d0585643ba00c863b0623d9c` |
| VISE Runner Bundle 1.1.0 Windows x64 ZIP for Darner tests | `332fa77015bf4265c0bed805743c5cc403760ab1f9b37d01b5d8a366fb8755df` |

The source ZIP is the GitHub tag archive, with root `Kerosene-0.11.1-alpha/`. A repacked or regenerated ZIP may have different bytes. A mismatch stops the process. Review the upstream input before changing a pin.

## Compile and test

From the root of a clean checkout, use a PowerShell window. Adjust the two filenames to match your downloads.

```powershell
py -3.11 build.py ..\Kerosene-0.11.1-alpha.zip
py -3.11 package.py ..\Kerosene-0.11.1-alpha-larp.zip
```

1. `build.py` verifies the archive and stages only the C++ sources, headers and ViceHook SDK under `build/source`. It initializes a local Git repository there, checks the patch, applies it and copies `src/` and the three files under `bridge/`. No remote is added.
2. `tools/compile.cmd` builds `build/source/build/Kerosene.asi` and `build/source/build/ShadesUpPhoto.asi` with MSVC x64. It runs fade-only startup, optional nose-fit validation, the live-buffer handover, menu, fit, companion, catalog, camera transition, native animation handoff and moving arm tests and loads the helper in a mock VISE host to check the pause clock, character identity and shutdown. These operate on synthetic inputs. The plugin is never loaded into a game during these tests.
3. `package.py` checks both plugin versions and the original release digest, compiles `ShadesUp.exe` with both payload hashes, runs installer tests on an isolated fixture and verifies upstream license files. It produces a release ZIP and checksum under `dist/`. With `--test-only`, packaging stops after validation. Input archives and test fixtures stay out of the release.
4. For another build, use `build.py ... --out build2` followed by `package.py ... --build build2 --out dist2` with fresh paths outside anything you plan to publish. Use the same toolchain for byte comparisons. The MSVC command maps absolute source paths to a virtual `S:\source` for deterministic object generation. It does not create a drive or write files there.

For all upgrade tests, place the original Windows PC ZIPs for Beta 1, Beta 2, Beta 3 and Beta 4 beside this checkout. Supply the original VISE Runner 1.1.0 Windows x64 ZIP to exercise install, loader rejection and restore under Darner. The test harness verifies the archives and never runs the supplied loaders.

```powershell
py -3.11 package.py ..\Kerosene-0.11.1-alpha-larp.zip --test-only --beta1 ..\Shades-Up-0.1.0-beta.1-Windows-PC.zip --beta2 ..\Shades-Up-0.1.0-beta.2-Windows-PC.zip --beta3 ..\Shades-Up-0.1.0-beta.3-Windows-PC.zip --beta4 ..\Shades-Up-0.1.0-beta.4-Windows-PC.zip --vise ..\VISE-Runner-Bundle-1.1.0-windows-x64.zip
```

These tests use the release binaries in an isolated fixture with and without VISE. They check that upgrading preserves the stock backup, key bindings and fits, and that restoring returns the installation to stock. The installer uses standard Windows Forms and .NET file APIs. It has no network, process-launch, self-update or elevation step. It compares plugin hashes, checks the loader and resources for installation, and only restores a verified original. When `vise_core.dll` is present beside the executable, setup installs a companion helper into `plugins`. The installer uses a receipt and a digest to distinguish that helper from manual installs. The host trainer retains its upstream settings, including its own update checker.

## Before publishing a new build

- Review the patch against the approved upstream tag. Preserve the upstream notices and refresh the two language guides, version marker, assembly metadata and checksum pins together.
- Close the game before a file swap. Use a clean, separate PC installation to check the actual release asset. Verify the menu action, Num 5, both directions, hair overrides, switching in both directions, custom bindings, headgear, release, restart and restore. Check Photo Mode during and after the pause with VISE, then test regular play without VISE.
- Check the archived plugin and installer hashes against the tested build. Publish only the release ZIP and external checksum as release assets. Keep the build, fixture, logs, personal configuration and game files private.

## 中文摘要

开发者请使用上表指定的两个原包。第一个命令构建并运行模拟测试，第二个命令在隔离目录测试安装与还原，然后生成玩家压缩包及校验文件。整个过程不需要启动游戏。正式公开前仍需在独立安装目录实机复测。普通玩家请阅读[中文版安装说明](docs/Guide.zh-CN.md)。
