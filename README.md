# Simpler - Made with Qt

Suggested donation of 3 GBP

[![BuyMeACoffee](https://raw.githubusercontent.com/pachadotdev/buymeacoffee-badges/main/bmc-blue.svg)](https://buymeacoffee.com/pacha)

## Goals 

Simpler is a lightweight Integrated Development Environment (IDE) for the R Programming Language, built using the Qt framework, with the goal of providing a minimal expansion over the R GUI for Windows but multiplatform (Linux, Windows and MacOS).

I find the R GUI really nice but too minimal for some users, so Simpler aims to be something in between the R GUI and Stata, organizing eerything into a single window while keeping things simple and fast.

Here is a screenshot of the current version:

![simpler](screenshot.png "Simpler")

## Features

Simpler offers a clean and user-friendly interface for writing, running, and debugging R code. It includes syntax highlighting, an integrated R console, and built-in light and dark themes.

Use **Terminal > New Terminal** to open additional shell tabs alongside the R console. New tabs start in the open directory (or your home directory); existing shell tabs keep their own working directories. On Windows, Simpler prefers Cygwin bash, then PowerShell, then CMD; on Linux and macOS it uses the shell specified by `SHELL`, falling back to bash.

Features in progress:

* code completion
* version control pane
* better R Markdown/Quarto support

Nice features for R packages developers: Highlighting for C/C++ code, after all I use lots of C++ in my R packages.

## Why Simpler?

Minimal approach: I tried Positron and it is just not for me. I prefer a lightweight, fast, and simple R-focused IDE. Simpler is designed to be minimalistic and efficient, allowing myself to focus on R code without unnecessary distractions. Plus, with my arthritis I am more of a keyboard user than a mouse user.

## Installers

I provided an installer for Windows. You can download it [here](https://github.com/pachadotdev/simpler/releases/download/v0.4.0/Simpler-0.4.0-Setup.exe).

The installer is built using GitHub Actions (this provides a clean room) but you need to click "More info" and then "Run anyway" when you open the installer as I do not currently have a paid license to sign my installers.

![simpler](windows1.png "Click 'More Info'")
![simpler](windows2.png "Then 'Run anyway'")

## Build and test

```bash
./build.sh --clean
./build/bin/simpler
```

*If you build on Ubuntu*: You will need to install extra dependencies

```bash
sudo apt-get install qt6-base-dev
```

## Package

I use Manjaro, so this is how I package the app. Please open an issue if you would like an installer
for Ubuntu, Fedora, or another distribution of the extremely fragmented Linux ecosystem.

```bash
./build.sh --package
sudo pacman -U simpler-*.pkg.tar.zst
```

## License

Simpler is licensed under the Apache License 2.0. See the [LICENSE](LICENSE) file for details.

## Support this work

Please consider donating on [Buy Me A Coffee](https://buymeacoffee.com/pacha) or sponsoring me on [GitHub](https://github.com/sponsors/pachadotdev).
