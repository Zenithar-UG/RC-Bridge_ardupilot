# ArduPilot Rover for RC-Bridge

This is a modified version of [ArduPilot](https://github.com/ArduPilot/ardupilot). RC-Bridge is a control console for
radio-controlled model ships. Its web demo runs the ArduRover simulator (SITL) in the visitor's browser, and this
repository holds the complete source code of that program.

This project is not affiliated with or endorsed by the ArduPilot project.

## What was changed

Based on ArduPilot commit [`460f76262d`](https://github.com/ArduPilot/ardupilot/commit/460f76262d185952cbcc862aa1eb5e9326881eef), changed on 2026-12-31:

- [`libraries/SITL/SIM_MotorBoat.h`](libraries/SITL/SIM_MotorBoat.h)
- [`libraries/SITL/SIM_Sailboat.cpp`](libraries/SITL/SIM_Sailboat.cpp)
- [`libraries/SITL/SIM_Sailboat.h`](libraries/SITL/SIM_Sailboat.h)

The boat model of the simulator got a bow thruster, and its hull and engine values were fitted to a real model tug. The
changes are also available as a patch: [`rc-bridge/ardupilot.patch`](rc-bridge/ardupilot.patch).

Files that the program is not built from were left out: images, 3D models, prebuilt binaries for flight controllers,
recorded logs, and submodules that this build does not use. The remaining submodules are included as plain folders.
ArduPilot's own readme is [`README_ArduPilot.md`](README_ArduPilot.md).

## Which version belongs to the demo

Every release of the demo has a tag here with the same version number. The demo shows its version on the start page and
on the licence page.

## Build

You need Docker and about 1 GB of free disk space. Clone the repository (a downloaded ZIP file is not enough, because
ArduPilot's build reads the git data), then run:

    rc-bridge/build.sh

The result is `rc-bridge/out/ardurover.js` and `rc-bridge/out/ardurover.wasm`. The script uses the Emscripten image and
the Python packages with exactly the versions used for the demo.

## Licence

GNU General Public License, version 3 or (at your option) any later version, like ArduPilot itself. See
[`LICENSE`](LICENSE) and [`COPYING.txt`](COPYING.txt). Copyright: the ArduPilot Dev Team and the contributors named in
the source files. Parts under `modules/` have their own licences, which are included there.

There is no warranty, to the extent permitted by law. The changes were made for a simulator; they were not tested on a
real vehicle.
