# SoftRF-with-PlatformIO

A starting point for building [SoftRF](https://github.com/lyusupov/SoftRF) with
PlatformIO in VS Code, for nRF52840, ESP32 and ESP32-S3 boards.

It contains the board definitions, build settings, packaging scripts and an LED
blink test. **It does not contain SoftRF or its libraries.** Build a blink
firmware first to check your setup, then [add SoftRF](#add-softrf).

## Setup

1. Install [VS Code](https://code.visualstudio.com/) and
   [Git](https://git-scm.com/downloads).
2. In VS Code, open **Extensions**, install **PlatformIO IDE**, and restart
   VS Code when asked.
3. Clone this repo:

   ```sh
   git clone https://github.com/slash-bit/SoftRF-with-PlatformIO.git
   ```

4. In VS Code, choose **File > Open Folder** and open `SoftRF-with-PlatformIO`,
   the folder that contains `platformio.ini`.
5. Wait for PlatformIO to finish loading the project.

The first build for each chip family downloads its compiler and framework. It
needs an internet connection and takes longer than later builds.

## Build in VS Code

1. Click the PlatformIO icon (the alien head) in the left sidebar.
2. Under **Project Tasks**, expand a build, for example `meshtracker-x1-blink`.
3. Expand **General** and click **Build**.

![PlatformIO Project Tasks: expand a build, then click Build under General](docs/images/platformio-build.png)

> **Build option missing?** When you first expand a build, **Build** may not
> appear for a few seconds, and then the build collapses again. This is a
> PlatformIO quirk. Expand it a second time and the tasks will be there.

The build has worked when the terminal shows `SUCCESS`. The files are in
`.pio/build/<build name>/` (see [Output files](#output-files)).

### Clean and Full Clean

PlatformIO normally recompiles only what has changed. Sometimes it is good
practice to start fresh, using the tasks under **General**:

| Task | What it removes | When to use it |
|------|-----------------|----------------|
| **Clean** | The build's output folder: compiled files and firmware | After larger code changes, or if a build fails or behaves unexpectedly |
| **Full Clean** | The same, plus the libraries PlatformIO downloaded for that build | After adding or changing libraries, or if Clean did not help |

Run **Build** again afterwards. It will take longer, because everything is
recompiled. After a Full Clean, it may also need to download libraries again.
Neither task touches your source code or the `lib/` folder.

> **Do not keep your own files in `.pio/build/`.** Clean and Full Clean delete
> that build's folder. PlatformIO can also clear **all** of `.pio/build/` by
> itself after `platformio.ini` changes, even if you do not start a build. Copy
> any firmware you want to keep to another folder.

## Build from the command line

Run these commands from the project folder. The easiest way is to open a
terminal in VS Code with **PlatformIO: New Terminal** from the Command Palette
(`Ctrl+Shift+P`, or `Cmd+Shift+P` on macOS).

| Action | Command |
|--------|---------|
| Build one | `pio run -e meshtracker-x1-blink` |
| Build the default set | `pio run` |
| Build and upload | `pio run -e meshtracker-x1-blink -t upload` |
| Clean | `pio run -e meshtracker-x1-blink -t clean` |
| Full clean | `pio run -e meshtracker-x1-blink -t fullclean` |

Replace `meshtracker-x1-blink` with any name from [Builds](#builds). `pio run`
builds only the ones marked as default there.

If `pio` is not found in another terminal, use its full path:

- Windows (PowerShell):

  ```powershell
  & "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -e meshtracker-x1-blink
  ```

- macOS / Linux:

  ```sh
  ~/.platformio/penv/bin/pio run -e meshtracker-x1-blink
  ```

## Build on GitHub (example)

[`.github/workflows/build.yml`](.github/workflows/build.yml) is an example
GitHub Actions workflow. It builds `nrf52-s140v7` and `nrf52-s140v6` on GitHub,
so you do not need PlatformIO on your computer. It uses the files in your
GitHub repo: the placeholder for now, or SoftRF once you
[add it](#add-softrf) and push it.

1. Fork this repo, or push it to a GitHub repo of your own. In a fork, open the
   **Actions** tab and enable workflows.
2. The workflow then runs on **every push**. To start it **manually**, open
   **Actions**, select **Build firmware**, and click **Run workflow**. You need
   write access to the repo.
3. When the run finishes, open it and download the firmware under
   **Artifacts**. Each download is a zip containing the build's UF2 and DFU
   zip, so unzip it first. You need to be signed in to GitHub, and downloads
   expire after 90 days by default.

If both builds pass, the workflow also copies the UF2s and DFU zips to
[`binaries/`](binaries) and commits them to the branch that was built. The
folder always has the same file names, so new firmware replaces the old. The
commit message shows which commit it was built from.

- **Run `git pull` before your next push**, because the workflow may have added
  a commit.
- The commit does not start another build. The workflow adds no commit if the
  firmware has not changed, or if the branch has a newer commit.
- Git keeps every old version, so the repo grows with each new set of files.
  SoftRF includes the build date and time, so its firmware changes with every
  build, even if the code is the same.
- If branch rules block the workflow's commit, the **Update binaries folder**
  job fails. The firmware is still under **Artifacts**.
- If you only want the artifacts, delete the `binaries` job from `build.yml`.

Until you add SoftRF, the files in `binaries/` are the **placeholder** firmware,
which does nothing useful on a board.

A fork of a public repo is also public, including any code you add to it. To
build other boards, add their names from [Builds](#builds) to the `env` list
in `build.yml`. For T-Beam builds, also add their `.bin` files to the `path`
list.

## Builds

On nRF52840 boards, the **SoftDevice** is Nordic's Bluetooth software, stored
in flash alongside the bootloader. **Choose the build that matches the
SoftDevice version on your board.** Two boards of the same model can have
different versions. Copying a UF2 for S140 6.1.1 to a board that has 7.3.0
damages its SoftDevice.

### Blink test

Each blink build includes `SoftRF/blink/main.cpp` and the LED code for one
board, from `SoftRF/src/board/`. It flashes one LED per second, cycling through
the LEDs listed below, and prints a message to the serial port (115200 baud)
each time. It includes no SoftRF code.

| Build | Board | SoftDevice | LEDs | Default |
|-------|-------|------------|------|:-------:|
| `t1000e-blink` | Seeed SenseCAP T1000-E | S140 7.3.0 | Green | ✓ |
| `t1000e-s140v6-blink` | Seeed SenseCAP T1000-E (older) | S140 6.1.1 | Green | |
| `meshtracker-x1-blink` | Seeed SenseCAP Mesh-Tracker X1 | S140 7.3.0 | Green, red, blue | ✓ |
| `t-echo-blink` | LilyGO T-Echo | S140 6.1.1 | Green, red, blue | ✓ |
| `t-echo-s140v7-blink` | LilyGO T-Echo with an updated bootloader | S140 7.3.0 | Green, red, blue | |
| `tbeam-blink` | LilyGO T-Beam v1.x (ESP32) | – | Charge LED, then GPIO4 LED (v1.1 and later) | ✓ |
| `tbeam-s3-core-blink` | LilyGO T-Beam Supreme / S3 Core (ESP32-S3) | – | Charge LED | ✓ |

The two T-Beam builds also include XPowersLib, which controls the charge LED
through the power management chip. PlatformIO downloads it automatically.

### SoftRF (placeholder until you add it)

These builds compile everything in `SoftRF/` except the blink test and its LED
code. For now, that is only a placeholder `SoftRF/main.cpp` with empty
`setup()` and `loop()` functions. It checks that the build works, but **does
nothing useful on a board**. After you add SoftRF, these builds compile SoftRF
instead.

They use one shared nRF52840 board definition, not one for each model. SoftRF
detects the board when it starts, so your SoftRF version must support it.

| Build | SoftDevice | Includes | Default |
|-------|------------|----------|:-------:|
| `nrf52-s140v7` | S140 7.3.0 | Placeholder, or SoftRF once added | ✓ |
| `nrf52-s140v6` | S140 6.1.1 | Placeholder, or SoftRF once added | ✓ |
| `nrf52-s140v7-diag` | S140 7.3.0 | Same as `nrf52-s140v7`, plus crash tracing | |
| `nrf52-s140v6-diag` | S140 6.1.1 | Same as `nrf52-s140v6`, plus crash tracing | |

The `-diag` builds add `lib/softrf_diag`. If the firmware stops with a hard
fault, it saves the crash details and prints them over USB serial after the
restart.

### Output files

| Boards | Files in `.pio/build/<build name>/` |
|--------|-------------------------------------|
| nRF52840 | `SoftRF-<name>.uf2`: for the UF2 bootloader<br>`SoftRF-<name>.zip`: DFU package<br>`firmware.zip`: the same package, used by PlatformIO's **Upload** |
| T-Beam | `firmware.bin`, `bootloader.bin` and `partitions.bin` |

Every **Build** creates these files. `<name>` is the build name followed by
`-s140v6` or `-s140v7`, unless the build name already includes it. For example,
`t-echo-blink` creates `SoftRF-t-echo-blink-s140v6.uf2` and `.zip`. All of these
UF2 and named zip files start with `SoftRF-`, even for the blink and
placeholder builds.

`scripts/nrf52_uf2.py` runs after each nRF52840 build. It creates the UF2 with
`scripts/uf2conv.py`. PlatformIO creates `firmware.zip`, and the script makes
the named copy.

## Add SoftRF

Do this after a blink build works. You need the SoftRF source and the libraries
that go with **that version**. Other library versions may not work, because
some of SoftRF's libraries are modified.

1. Download or clone a SoftRF repo, such as
   [moshe-braner/SoftRF](https://github.com/moshe-braner/SoftRF).
2. Copy the **contents** of its `software/firmware/source/SoftRF/` folder into
   this project's `SoftRF/` folder. Merge the folders rather than replacing
   them, so that you keep `SoftRF/blink/` and `SoftRF/src/board/`. You should
   end up with `SoftRF/SoftRF.ino`, not `SoftRF/SoftRF/SoftRF.ino`.
3. **Delete the placeholder `SoftRF/main.cpp`.** PlatformIO can build
   `SoftRF.ino` without renaming it. If both files are there, the build fails
   with a "multiple definition of setup" error.
4. Copy everything inside `software/firmware/source/libraries/` into `lib/`,
   creating paths such as `lib/RadioLib/`. Keep `lib/softrf_diag/`.
5. For Moshe's version, update these two includes:

   | File | Change | To |
   |------|--------|----|
   | `SoftRF/src/driver/EPD.cpp` | `#include <Org_01.h>` | `#include <Fonts/Org_01.h>` |
   | `SoftRF/src/ui/Radar_EPD.cpp` | `#include <Picopixel.h>` | `#include <Fonts/Picopixel.h>` |

6. Run **Full Clean**, then **Build**, for `nrf52-s140v7` or `nrf52-s140v6`.

These steps were tested with moshe-braner/SoftRF commit `bdda2a17`, using the
libraries from the same repo. Both `nrf52-s140v7` and `nrf52-s140v6` built
successfully, but **the firmware was not tested on a board**. Other versions
may need different changes.

The T-Beam boards have only blink builds. To build SoftRF for them, you need to
add new builds to `platformio.ini`.

## Project layout

```
platformio.ini     all builds
ini/               shared nRF52 and ESP32 settings
boards/            board definitions
variants/          pin definitions
linker/            flash layout for S140 7.3.0
scripts/           UF2 and zip packaging
.github/workflows/ example build on GitHub
binaries/          firmware from the latest successful copy
lib/               softrf_diag; SoftRF's libraries go here
SoftRF/            SoftRF's source goes here
  main.cpp         placeholder; delete it when you add SoftRF.ino
  blink/           blink test
  src/board/       LED code for each board
```

## Credits and license

This project is licensed under [GPL-3.0](LICENSE). Files that have their own
license notice keep that license.

- Most board definitions and variants, and the S140 7.3.0 linker script, come
  from the [Meshtastic firmware](https://github.com/meshtastic/firmware)
  (GPL-3.0). Some have been changed. `boards/softrf-nrf52840.json` and
  `variants/softrf-nrf52840/` are based on the PCA10056 board in the
  [Adafruit nRF52 core](https://github.com/adafruit/Adafruit_nRF52_Arduino).
- The nRF52 variant files include code by Arduino LLC, Sandeep Mistry and
  Adafruit Industries (LGPL-2.1 or later; see the file headers).
- `scripts/uf2conv.py` comes from
  [Microsoft UF2](https://github.com/microsoft/uf2), by way of Meshtastic
  ([MIT License](scripts/LICENSE-uf2.txt)).
- [SoftRF](https://github.com/lyusupov/SoftRF) was created by Linar Yusupov.
  SoftRF and its libraries are not included here and have their own licenses.
