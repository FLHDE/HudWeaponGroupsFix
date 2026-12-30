# HudWeaponGroupsFix

Prevents the weapon group buttons from the [Advanced Widescreen HUD mod](https://www.moddb.com/mods/freelacer-advanced-widescreen-hud) from flickering when minimizing the weapon list and status window.

## Installation instructions
Download the `HudWeaponGroupsFix.zip` file from [the latest release](https://github.com/FLHDE/HudWeaponGroupsFix/releases/latest). Extract the zip's contents to the `EXE` folder of your Freelancer installation. Next, open `dacom.ini` and append `HudWeaponGroupsFix.dll` to the `[Libraries]` section, below `HudWeaponGroups.dll`.

## Build instructions
Build the project using the `NMAKE` tool from Visual C++ 6.0. This will output the `HudWeaponGroupsFix.dll` file in the project's root folder. Building the project using other compilers may require the code to be modified.
