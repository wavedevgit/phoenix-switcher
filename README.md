
# Discord Phoenix Switcher

A lightweight native GUI for switching between Discord's standard and experimental Phoenix clients, written in C++ using FLTK.

Supports Windows, macOS and Linux (x64 and ARM64).

## Download

[Latest release](../../releases/latest)

## Usage

Close Discord, select its installation directory and enable Phoenix. Restart Discord to apply the changes.

The switcher creates `launcher_settings.toml` containing:

```toml
distribution = "phoenix"
```

Switching back removes the file or restores the previous configuration.

**Note:** Phoenix is alpha-gated. This utility does not bypass account eligibility restrictions.

## Building

Requires C++17, CMake and FLTK.

```sh
cmake -S . -B build
cmake --build build --config Release
```

Not affiliated with Discord.
