#pragma once
#include <algorithm>
#include <cmath>

namespace ag {
struct BrakeRotor {
    double tempC = 20.0;

    double torqueScale() const {
        if (!std::isfinite(tempC)) return 1.0;
        return 1.0 - 0.5 * std::clamp((tempC - 450.0) / 300.0, 0.0, 1.0);
    }

    // SI units. Apply to the combined torque after slip control.
    double apply(double omega, double torque, double inertia, double speed, double dt) {
        if (!std::isfinite(tempC)) tempC = 20.0;
        if (!std::isfinite(omega)) return 0.0;
        if (!(dt > 0) || !std::isfinite(dt) || !(inertia > 0) ||
            !std::isfinite(inertia) || !std::isfinite(torque) || !std::isfinite(speed))
            return omega;

        const double applied = std::max(0.0, torque) * torqueScale();
        const double initial = std::abs(omega);
        const double delta = dt * applied / inertia;
        const double remaining = std::max(0.0, initial - delta);
        // Integrate only until lock. Effective inertia includes the tyre solver term.
        const double movingTime = delta > initial ? dt * (initial / delta) : dt;
        const double work = applied * movingTime * (initial + remaining) * 0.5;
        const double conductance = 18.0 + 2.0 * std::min(std::abs(speed), 100.0);
        // Lumped heat capacity 4000 J/K, implicit cooling to 20 C.
        const double rise = (tempC - 20.0 + work / 4000.0) /
                            (1.0 + dt * (conductance / 4000.0));
        if (std::isfinite(rise)) tempC = 20.0 + std::clamp(rise, 0.0, 1180.0);
        return std::copysign(remaining, omega);
    }
};
}
