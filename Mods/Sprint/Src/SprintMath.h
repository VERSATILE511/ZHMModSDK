#pragma once

#include <cmath>

namespace SprintMath {
    // Fastest movement (metres per second) we treat as normal walking or running.
    // Anything quicker is a teleport, save load or cutscene, and is left alone.
    constexpr float c_MaxNaturalSpeed = 10.f;

    // Given how far 47 moved this frame (Z is up), works out the extra
    // horizontal distance to add. Returns false if nothing should be added.
    inline bool ExtraStep(float dx, float dy, float dz, float dt, float multiplier, float& outX, float& outY) {
        if (dt <= 0.f || multiplier <= 1.f)
            return false;

        const float s_Flat = std::sqrt(dx * dx + dy * dy);

        if (s_Flat < 0.0001f || s_Flat > c_MaxNaturalSpeed * dt)
            return false;

        // Mostly vertical movement means a ladder, drainpipe or climb.
        if (std::fabs(dz) > s_Flat)
            return false;

        outX = dx * (multiplier - 1.f);
        outY = dy * (multiplier - 1.f);
        return true;
    }
}
