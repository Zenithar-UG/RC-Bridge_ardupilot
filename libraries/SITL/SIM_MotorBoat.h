/*
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
/*
  MotorBoat simulator class
*/

#pragma once

#include "SIM_Sailboat.h"

namespace SITL {

/*
  a MotorBoat simulator. We re-use SailBoat but force motor_connected and sail_area to 0
 */
class MotorBoat : public Sailboat {
public:
    MotorBoat(const char *frame_str) : Sailboat(frame_str) {
        motor_connected = true;
        sail_area = 0.0;
        bow_thruster_ch = 3;    // SERVO4: bow thruster (RC-Ship-Helm)
        // RC-Ship-Helm, fitted to logged lake runs (sim/log_dynamics.py): coasting dv/dt = -0.18 v^2,
        // displacement hull stays below hull speed (~1.7 m/s at full throttle), turning circle ~1.8 m
        // at full rudder (the default). The model mass is 2, so drag k = 0.18 * 2.
        hull_drag_k = 0.36f;
        hull_drag_lin = 0.0f;
        throttle_force_max = 0.36f * sq(1.7f);
        reverse_eff = 0.6f;     // propeller astern works worse
    }

    /* static object creator */
    static Aircraft *create(const char *frame_str) {
        return NEW_NOTHROW MotorBoat(frame_str);
    }
};

} // namespace SITL
