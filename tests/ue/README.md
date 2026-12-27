# Compare wheel samples in Unreal Engine 5.9

Use a Windows C++ host with the RallyDynamics module in its dependencies. Use the **same** host, compiler and fixture for both runs. Each source archive contains the plugin only.

1. Run `python tests/ue/fixture.py Fixture` at the project root (choose an unused path). It creates a 1,200 m synthetic straight, two default cars and no game assets.
2. Extract the v1.4.0 source archive into Plugins. Copy `WheelProbe.inl` beside the host test source. Include CoreMinimal.h and RallySim.h, define `RD_PRE15`, then include the inl. After engine initialization call `CheckWheelSamples(AbsoluteFixtureDirectory, AbsoluteOutputCsv)` on the game thread. Supply a fresh file path under an existing directory. Fail the run on a false return.
3. Rebuild with the v1.5.0 source archive, remove the define and save to a second file. Run `python tests/ue/compare_wheels.py previous.csv candidate.csv comparison.csv` with Python 3.11 and assertions enabled. This checks the old and new trajectories, matches 20,000 readings to the core, and writes a new file. Blank fields in the old API are unavailable channels.
4. The first test advances two independent races with the same player input for 1,000 ticks after countdown. Only one race calls GetCar. The five isolated tyre cases directly step the first car in the loaded race to bypass driver steering assistance and use fixed steering targets. GetCar reads the wheel data after each step. Ignore interpolated body poses in these isolated tests.

The two slip ratios are dimensionless. Contact force is in N, forward and left positive, with each tyre's own heading projected onto the road. A forced 20 cm body lift tests separation, not jump dynamics. Use the standalone test in `tests/wheel_forces.cpp` for a separate 15 m/s check.

## Check distance-based tyre response in v1.8.0

With the same flat two-car fixture, include `RelaxationProbe.inl` after `RallySim.h` in the test module. Call `CheckTyreRelaxation(AbsoluteFixtureDirectory)` after engine initialization. Treat a false return as a failed test. The probe checks the Blueprint flags, per-car settings, invalid input, different lateral forces with the option on, disabling it and the default after a new start. The distance measurements use the separate constrained C++17 test in `tests/relaxation.cpp`. The UE probe does not impose a fixed wheel load.

## Check wheel force limits in v1.9.0

Include `GripProbe.inl` after `RallySim.h` in the Windows test module. Call `CheckWheelGrip(AbsoluteFixtureDirectory)` after engine initialization and fail if it returns false. The fixture above supplies the synthetic road and two cars. The probe checks all four read-only properties, compares each value with the physics state with relaxation off and on, then exercises unloaded, invalid and over-limit readouts without advancing those injected states.

Run the wheel logger with v1.8.0 and v1.9.0 against the same fixture and compare the existing columns byte for byte. The separate constrained force sweep in `tests/grip.cpp` supplies the peak and recovery figures. The UE probe allows wheel loads to vary.
