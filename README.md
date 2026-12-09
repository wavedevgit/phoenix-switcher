# Discord Phoenix Switcher
C++17 / FLTK desktop GUI. Requires CMake and FLTK development libraries.

## Build
Linux (Debian/Ubuntu): `sudo apt install build-essential cmake libfltk1.3-dev`
macOS: `brew install cmake fltk`
Windows: install Visual Studio C++ tools, CMake and FLTK (e.g. via vcpkg: `vcpkg install fltk:x64-windows`). Supply the vcpkg CMake toolchain when configuring.

    cmake -S . -B build
    cmake --build build --config Release

Run the generated executable (or macOS app bundle). Quit Discord first. Use Detect Discord or Browse. Detection paths are heuristic: verify the actual directory where your Discord launcher expects launcher_settings.toml. This has not been verified against Phoenix builds. Linux Flatpak/Snap and custom installs may need manual selection or may be read-only. Do not run as administrator merely to bypass package restrictions.

Enable writes distribution = "phoenix". Switch back removes the managed file or restores a pre-existing file from backup. Ownership marker and backup live beside the configuration. Existing configurations are backed up, not merged. Externally changed files are not removed. If a write fails, inspect the backup and marker before retrying. Restart Discord manually. Account eligibility is enforced by Discord; this utility does not bypass it.

Source only; no platform binaries or runtime testing supplied.
