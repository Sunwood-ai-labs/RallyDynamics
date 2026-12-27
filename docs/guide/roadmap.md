# RallyDynamics roadmap

Each release isolates one change in behaviour and compares it with the previous public build under the same conditions. Implementation and acceptance checks are tracked separately.

[Live progress #15](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [Milestones](https://github.com/Sunwood-ai-labs/RallyDynamics/milestones) · [Open acceptance tests](https://github.com/Sunwood-ai-labs/RallyDynamics/issues?q=is%3Aissue+is%3Aopen+label%3Avalidation) · [Releases and ZIPs](https://github.com/Sunwood-ai-labs/RallyDynamics/releases) · [Track a check by ID](/guide/tracking)

## Read the measurements

Select a commit in the [CI runs](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml). The Summary shows braking distance, tyre pressure, rotor temperature and drag. Each group uses its own maximum to scale the bars. Signed values show which way the car drifted and how far the wake moved.

These values come from the standalone C++17 simulation. The acceptance issue for each version records the UE run and the downloaded ZIP check separately.

## Verify the recording against the measurements

Starting with v1.5.0, run the previous release and the candidate under the same conditions for each change. Use matching scales and label the version, units, and time or distance. Play the start, the point where the behaviour changes, and the end. Check each against the source data. Identify unavailable baseline measurements and untested conditions.

[Read wheel forces and slip](https://sunwood-ai-labs.github.io/RallyDynamics/guide/articles/v1.5.0-wheel-forces) · [v1.5.0 results](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/8)

- **v1.5.0** Compare forces and slip at all four wheels during straight driving, braking and steady steering. Inspect steering reversal and loss of contact.
- **v1.6.0** Compare left and right circles, then plot combined tyre force against the friction limit at five slip levels.
- **v1.7.0** Check velocity and force signs as the vehicle stops and reverses on level ground and on both slopes.
- **v1.8.0** Compare the distance to 63% of steady lateral force at 10 and 20 m/s.
- **v1.9.0** Compare peak force, sliding force and recovery for all four wheels.

Use the [validation issue template](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/new?template=validation.md) to record the implementation issue, inputs, CI run, measurements and video time ranges. Keep the recordings internal. Publish the plugin reproduction steps and results on GitHub. [Tracker #15](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) indexes a later recording made with the v1.4.0 ZIP covering the four features introduced in v1.1.0 through v1.4.0.

## Release sequence

[v1.0.0](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.0.0) is the baseline. The first two increments have retrospective test records. From v1.3.0 onward, implementation and acceptance each have a dedicated issue. Version numbers show intended order. Check Releases for availability and the linked issues for evidence.

| Version | Scope | Code | Tests | Condition to advance |
|---|---|---|---|---|
| [v1.1.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/1) | Split grip | [Release](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.1.0) | [#1](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/1) | Mirror a wet strip. Drift changes sign and forward distances agree within 1 mm. |
| [v1.2.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/2) | Tyre pressure | [Release](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.2.0) | [#2](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/2) | Compare cold and hot pressure, then disable the correction and match the reference run. |
| [v1.3.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/3) | Brake heat and fade | [#3](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/3) | [#4](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/4) | Check cooling at two speeds, fade limits and 800 steps with the model off. |
| [v1.4.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/4) | Wind and wake drift | [#5](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/5) | [#6](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/6) | Reverse the wind, check wake direction and compare 1,000 calm steps. |
| [v1.5.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/5) | Wheel force telemetry | [#7](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/7) | [#8](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/8) | Compare four wheel readings between core and UE. Sampling must leave the trajectory unchanged. |
| [v1.6.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/6) | Combined-slip checks | [#9](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/9) | [#10](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/10) | Mirror a 50 m circle within 1% and test the combined force limit at five brake inputs. |
| [v1.7.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/7) | Stops and reversing | [#11](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/11) | [#12](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/12) | Hold, brake and reverse on 0% and ±5% grades without divergence or unintended oscillation. |
| [v1.8.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/8) | Transient tyre response | [#13](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/13) | [#14](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/14) | Double speed. Distance to 63% of steady lateral force should agree within 5%. |
| [v1.9.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/10) | Wheel grip limits | [#24](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/24) | [#25](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/25) | All 128 sweeps must lose 15–17% beyond peak, then recover within 0.1% of peak. |

## How a release closes

1. Fix the inputs, seed and time step against the previous tag. Identify both expected changes and invariants.
2. Run the targeted test and every earlier regression. Record the conditions and numbers in the implementation issue.
3. Build a UE 5.9 project from the candidate ZIP and check the public API and the AI finish. Record hardware checks separately.
4. Check CI, both documentation languages and the deployed pages. Publish the tag and ZIP. Retrieve the asset, match the commit and SHA-256, then close the verification issue and milestone.

A regression pauses integration of the next change. Reproduce the failing case against the previous ZIP and add that case to the tests. Fixes to a published build ship as patch releases with new tags.

## Selecting the next experiment

Use [64 physics checks](/guide/physics-checks) and [42 plugin and API checks](/guide/feature-checks) to choose future increments. Some cover related behaviours. Counts do not measure shipped features or completion. Numeric targets are proposed checks. Measured results live with each release.

| Area | Physics | Features & API | Order of experiments |
|---|---:|---:|---|
| Wheel telemetry and friction | [8](/guide/physics-checks#group-1) | [4](/guide/feature-checks#group-1) | Forces → load sensitivity → low speed → response distance |
| Contact patch and tyre structure | [6](/guide/physics-checks#group-2) | [3](/guide/feature-checks#group-2) | Patch length → carcass → curb → pressure by surface |
| Tyre heat, wear and damage | [12](/guide/physics-checks#group-3) | [2](/guide/feature-checks#group-3) | Heat balance → history → local wear → leakage |
| Water and surface evolution | [12](/guide/physics-checks#group-4) | [4](/guide/feature-checks#group-4) | Temperature → water mass → drainage → track evolution |
| Suspension, steering and brakes | [7](/guide/physics-checks#group-5) | [4](/guide/feature-checks#group-5) | Steer → feedback → brake bias → heat transfer |
| Drivetrain, aero and failure | [13](/guide/physics-checks#group-6) | [6](/guide/feature-checks#group-6) | Differential → shifts → aero → damage propagation |
| AI, repeatable runs and sensors | — | [18](/guide/feature-checks#group-7) | Replay inputs → driver traits → ranging → avoidance |
| Off-road and soil mechanics | [6](/guide/physics-checks#group-8) | [1](/guide/feature-checks#group-8) | Materials → sinkage → ruts → particle balance |

Each area is a collection of candidates. Promote one reproducible check with a measurable result into a milestone at a time. Rendering, vehicle and course distribution, and game-specific screens stay with the host.
