#include "Rally/vehicle.h"
#include <cassert>
#include <limits>

int main() {
    ag::Track t;
    t.n = 256;
    t.m = 81;
    t.off0 = -10;
    for (int i = 0; i < t.n; ++i) t.P.emplace_back(i, 0, 0);
    t.tx.assign(t.n, 1);
    t.ty.assign(t.n, 0);
    t.K.assign(t.n, 0);
    t.W.assign(t.n, 12);
    t.H.assign(t.n * t.m, 0);
    t.G.assign(t.n * t.m, 200);
    ag::Car car;
    car.place(t, 32, 0);
    car.v = {33, 0, 0};
    for (auto& w : car.wh) w.om = 100;
    car.in.brake = 0.7;
#ifndef BRAKE_BASELINE
    assert(!car.brakeThermalsEnabled);
    auto active = car;
    active.setBrakeThermals(true);
    auto hot = active;
    hot.rotors[0].tempC = 800;
#endif
    for (int i = 0; i < 800; ++i) {
        car.in.hand = i >= 600;
        car.step(t, 0.0025);
        assert(std::isfinite(car.speed()));
        #ifdef RALLY_DUMP_STEPS
        std::printf("%a %a %a", car.p.x, car.speed(), car.rpm);
        for (auto& w : car.wh) std::printf(" %a %a", w.om, w.ts);
        std::puts("");
        #endif
#ifndef BRAKE_BASELINE
        active.in.hand = car.in.hand;
        active.step(t, 0.0025);
        if (i == 0) {
            hot.step(t, 0.0025);
            assert(hot.wh[0].om > active.wh[0].om);
            assert(hot.wh[1].om == active.wh[1].om);
        }
        for (int j = 0; j < 4; ++j) {
            assert(car.rotors[j].tempC == 20);
            assert(std::abs(active.wh[j].om - car.wh[j].om) < 1e-9);
        }
#endif
    }
#ifndef BRAKE_BASELINE
    assert(active.rotors[0].tempC > 20 && active.rotors[2].tempC > 20);
    std::fprintf(stderr, "front=%.6f rear=%.6f speed=%.6f\n",
                 active.rotors[0].tempC, active.rotors[2].tempC, car.speed());
    active.setBrakeThermals(false);
    for (auto& r : active.rotors) assert(r.tempC == 20 && r.torqueScale() == 1);

    ag::BrakeRotor rotor;
    assert(rotor.apply(-10, 1000, 2, 0, 1) == 0);
    assert(std::abs(rotor.tempC - (20 + 100.0 / 4018)) < 1e-12);
    assert(rotor.apply(0, 1000, 2, 0, 1) == 0 && rotor.tempC < 20 + 100.0 / 4018);
    rotor.tempC = 450;
    assert(rotor.torqueScale() == 1);
    rotor.tempC = 600;
    assert(rotor.torqueScale() == 0.75);
    rotor.tempC = 750;
    assert(rotor.torqueScale() == 0.5);
    assert(rotor.apply(100, 100, 2, 0, 1) == 75);
    ag::BrakeRotor idle{600}, moving{600};
    for (int i = 0; i < 4000; ++i) {
        idle.apply(0, 0, 2, 0, 0.0025);
        moving.apply(100, 0, 2, 30, 0.0025);
    }
    assert(20 < moving.tempC && moving.tempC < idle.tempC && idle.tempC < 600);
    std::fprintf(stderr, "cooling 10s idle=%.6f moving=%.6f\n", idle.tempC, moving.tempC);
    for (double bad : {std::numeric_limits<double>::quiet_NaN(),
                       std::numeric_limits<double>::infinity(),
                       -std::numeric_limits<double>::infinity()}) {
        rotor.tempC = bad;
        assert(rotor.apply(bad, 100, 2, 0, 1) == 0 && rotor.tempC == 20);
        assert(rotor.apply(10, bad, 2, 0, 1) == 10);
        assert(rotor.apply(10, 100, bad, 0, 1) == 10);
        assert(rotor.apply(10, 100, 2, bad, 1) == 10);
        assert(rotor.apply(10, 100, 2, 0, bad) == 10);
        assert(rotor.tempC == 20);
    }
#endif
}
