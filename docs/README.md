<div align="center">

<img width="160" height="160" align="center" src="./favicon.webp" alt="SnowMC Logo">

<h1>
<a style="color:#7dcfff" href="https://github.com/davidykmisha2015-prog/SnowMC">SnowMC</a>
</h1>

A clean, fast, native **C++/Qt6** fork of Prism Launcher with offline account support, custom authentication servers, and winter-themed customization.

This project is **not** endorsed by or affiliated with Prism Launcher.

Based on Prism Launcher **11.1.1**

<div>

[![GitHub Stars](https://img.shields.io/github/stars/davidykmisha2015-prog/SnowMC?label=Stars&style=for-the-badge&color=%237dcfff)](https://github.com/davidykmisha2015-prog/SnowMC/stargazers)
![DRM Free Badge](https://img.shields.io/badge/drm-free-%237dcfff?style=for-the-badge)
[![GitHub License](https://img.shields.io/github/license/davidykmisha2015-prog/SnowMC?style=for-the-badge&color=%237dcfff)](https://github.com/davidykmisha2015-prog/SnowMC/blob/develop/LICENSE)

</div>

</div>

## Features

- **Unrestricted Offline Mode:** Play Minecraft offline without requiring a Microsoft account.
- **Custom Auth & Ely.by Support:** Seamless integration with [Ely.by](https://ely.by/) and custom `authlib-injector` authentication servers so skins work out of the box without extra mods.
- **Native Performance:** Written in **C++20 and Qt6** — launches instantaneously with minimal RAM overhead compared to Electron-based launchers.
- **Clean Default UI:** Starts with clean system themes and Microsoft Fluent icons out of the box, with optional dark/light themes available in settings.
- **Winter & Fun Extras:** Built-in animated snow effect and customizable animated GIF cat packs with image cropping support.
- **Clipboard Screenshots:** Automatic copying of in-game screenshots directly to your clipboard history without needing mods.
- **Full Prism Launcher Ecosystem:** Direct instance management, modpack and mod downloads from **Modrinth** and **CurseForge**, automatic Java management, and official Prism metadata stability.

## Installation

### Releases & Development Builds

Prebuilt binaries for **Windows** (and other supported platforms) are available via:

- **[GitHub Releases](https://github.com/davidykmisha2015-prog/SnowMC/releases)** — packaged builds ready to extract and run (`SnowMC.exe`).
- **[GitHub Actions](https://github.com/davidykmisha2015-prog/SnowMC/actions)** — latest automated CI builds directly from the `develop` branch.

> **Portable Mode:** Create an empty `portable.txt` file next to `SnowMC.exe` to store all instances, accounts, and settings inside the launcher folder.

## Building from Source

SnowMC uses **CMake (3.25+)**, **C++20**, and **Qt 6.8+**. To compile it locally, follow the standard [Prism Launcher build instructions](https://prismlauncher.org/wiki/development/build-instructions/):

```bash
git clone [https://github.com/davidykmisha2015-prog/SnowMC.git](https://github.com/davidykmisha2015-prog/SnowMC.git)
cd SnowMC
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build