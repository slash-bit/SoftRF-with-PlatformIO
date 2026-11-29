# PlatformIO post-build script for the Adafruit nRF52 UF2 bootloader:
#   - converts firmware.hex to a UF2 file (family 0xADA52840)
#   - copies PlatformIO's DFU package, firmware.zip, to a named zip
#     (firmware.zip stays: "Upload" uses it)
#
# Both are named after the env and the SoftDevice they need, e.g.
#   SoftRF-nrf52-s140v7.uf2 / .zip, SoftRF-t-echo-blink-s140v6.uf2 / .zip
# The SoftDevice comes from the image's start address, not from the board
# JSON, so the name cannot disagree with the linker script. A 6.1.1 image
# (0x26000) copied to a 7.3.0 board overwrites the end of its SoftDevice.
#
# Also usable by hand:
#   python scripts/uf2conv.py .pio/build/<env>/firmware.hex -c -f 0xADA52840 -o out.uf2

import glob
import os
import shutil
import sys
from os.path import basename, join

Import("env")  # noqa: F821 -- provided by SCons

APP_START_SD = {0x26000: "s140v6", 0x27000: "s140v7"}


def hex_start_address(hex_path):
    """Lowest address in an Intel HEX file."""
    base, lowest = 0, None
    with open(hex_path) as f:
        for line in f:
            if not line.startswith(":"):
                continue
            count, addr, rtype = int(line[1:3], 16), int(line[3:7], 16), int(line[7:9], 16)
            if rtype == 0x04:
                base = int(line[9:13], 16) << 16
            elif rtype == 0x02:
                base = int(line[9:13], 16) << 4
            elif rtype == 0x00 and count:
                a = base + addr
                lowest = a if lowest is None else min(lowest, a)
    return lowest


def image_name(env, hex_path):
    """(SoftRF-<env>[-s140vN], start address) of a built image"""
    start = hex_start_address(hex_path)
    sd = APP_START_SD.get(start)
    if sd is None:
        sys.exit(f"nrf52_uf2: unexpected start address in {hex_path}: {start}")

    name = env.subst("$PIOENV")
    if sd not in name:
        name += "-" + sd
    return f"SoftRF-{name}", start


def hex_to_uf2(source, target, env):
    hex_path = target[0].get_abspath()
    build_dir = os.path.dirname(hex_path)
    name, start = image_name(env, hex_path)
    uf2_path = join(build_dir, name + ".uf2")

    # remove older UF2s (incl. the former firmware.uf2) so only the right one is there
    for old in glob.glob(join(build_dir, "*.uf2")):
        os.remove(old)

    uf2conv = join(env.subst("$PROJECT_DIR"), "scripts", "uf2conv.py")
    env.Execute(
        env.VerboseAction(
            f'"{sys.executable}" "{uf2conv}" "{hex_path}" -c -f 0xADA52840 -o "{uf2_path}"',
            f"Generating {basename(uf2_path)} (app at 0x{start:X})",
        )
    )


def copy_dfu_zip(source, target, env):
    zip_path = target[0].get_abspath()
    build_dir = os.path.dirname(zip_path)
    name, _ = image_name(env, env.subst("$BUILD_DIR/${PROGNAME}.hex"))

    # remove older named zips so only the right one is there
    for old in glob.glob(join(build_dir, "SoftRF-*.zip")):
        os.remove(old)

    print(f"Copying {basename(zip_path)} to {name}.zip")
    shutil.copyfile(zip_path, join(build_dir, name + ".zip"))


env.AddPostAction("$BUILD_DIR/${PROGNAME}.hex", hex_to_uf2)  # noqa: F821
env.AddPostAction("$BUILD_DIR/${PROGNAME}.zip", copy_dfu_zip)  # noqa: F821
