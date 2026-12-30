# QuietStreets

<img src="banner.png" alt="Quiet Streets" width="600">

A small VISE plugin that silences a handful of background voice lines that repeat far too often.

## What it does

- Mutes one group of 25 ambient voice lines. All other speech and sound is left alone.
- Has no settings, hotkeys or log files of its own.
- Stops a line before its audio is loaded, so nothing is cut off halfway.
- Does nothing if the code it expects is not there, for example after an update.

## Install

1. Install VISE.
2. Copy `QuietStreets.asi` into your `plugins` folder.

To uninstall, delete the file.

VISE lets only one plugin hook a given function, so QuietStreets can clash with other plugins that change speech.

## Build

You need MinGW-w64 with C++20 support and the VISE source, for `vise.h`. Replace `path/to/VISE` with your copy:

```sh
x86_64-w64-mingw32-g++ -std=c++20 -O2 -Wall -Wextra -I"path/to/VISE/sdk/include" -shared -static -s src/plugin.cpp -o QuietStreets.asi
```

## Mute other lines

The muted lines are in the `kMuted` table at the top of `src/plugin.cpp`. Each entry is a voice, a line type and a recording number. Edit the table and build again.

portwatch-verify-rjfosu57omzc
