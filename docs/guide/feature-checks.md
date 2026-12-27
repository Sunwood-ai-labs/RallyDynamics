# 42 feature and API checks

[Roadmap](/guide/roadmap) · [Live progress](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [Track a check by ID](/guide/tracking)

These are proposed experiments and regression checks. A listed test does not imply that the feature has shipped or passed. IDs identify checks, independent of release order. The list covers 26 core behaviours and 16 interfaces to host applications.

## Wheel telemetry and friction {#group-1}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F07 | Instrument feed | API | Received speed, RPM, gear and sequence number match the instrument log at the same timestamp. |
| F08 | Motion output | API | Axis- and unit-tagged lateral acceleration and yaw rate reverse sign between turns and streaming can stop at rest. |
| F16 | Cold pressure | Core | Changing only front-left cold pressure alters only that initial reading in the before-and-after trace. |
| F26 | Asymmetric puddles | Core | Mirroring puddle contact swaps wet wheels and reverses braking pull. |


## Contact patch and tyre structure {#group-2}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F17 | Contact patch shear | Core | Steady opposite turns reverse the lateral component of tread displacement at the contact patch. |
| F18 | Sidewall deflection | Core | At constant load lower inflation increases sidewall deflection. |
| F31 | Per-wheel tuning | Core | Reloading edited right-rear friction, longitudinal stiffness and damping preserves the other three wheels. |


## Tyre heat, wear and damage {#group-3}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F19 | Thermal response | Core | Cold and warm runs at equal speed and steering angle expose both temperatures and lateral force rise times. |
| F83 | Tyre change command | API | A stationary change updates the fitted set identifier at restart and preserves wear on the removed set. |


## Water and surface evolution {#group-4}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F21 | Surface transitions | API | Each wheel reports a surface change where its path crosses the mapped boundary. |
| F22 | Track degradation | Core | After ten passes displaced gravel changes grip relative to an untouched strip and reset clears the difference. |
| F25 | Surface drying | Core | Both patches remain wet just after rain and the sunny patch crosses the dry threshold first. |
| F28 | Rain and grip controls | API | Four equal-speed stops across two grip levels and two rain visuals give equal distances within each grip level. |


## Suspension, steering and brakes {#group-5}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F05 | Independent pedals | API | Simultaneous throttle, brake and clutch inputs retain distinct axis values in the input trace. |
| F06 | Steering latency | API | Receive and response timestamps yield median and peak latency per device for 20 small inputs and 20 reversals. |
| F29 | Vehicle setup isolation | Core | Editing springs, damping and brake bias on one vehicle leaves other vehicles and defaults unchanged. |
| F36 | Force feedback | API | Wheel force reverses between left and right turns and disabling vibration removes only the kerb component. |


## Drivetrain, aero and failure {#group-6}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F30 | Torque curve | Core | Full-throttle samples compare drive force at matching RPM in the edited band before and after the change. |
| F33 | Permanent dents | Core | After a left wall strike only the left body panel retains displacement at rest. |
| F34 | Steering and brake faults | Core | At matched impact speeds and angles the immediate speed loss is recorded separately from later straight-line drift and stopping distance. |
| F82 | Refuelling command | API | A refuelling request returns departure delay and adds the lesser of requested fuel and available capacity. |
| F118 | Structural deformation | Core | Matched-angle wall impacts yield recorded residual node offsets and width changes in the beam structure. |
| F119 | Contact sensor | API | Even with damage disabled contacts report time, impulse and whether the target is a wall or vehicle. |


## AI, repeatable runs and sensors {#group-7}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F12 | Initial state restore | API | Restoring over different defaults recovers the saved setup, pose, wear multiplier and random seed. |
| F14 | Input replay checks | API | Resimulation reports the first position or event-order mismatch time or a complete match. |
| F40 | Side-by-side clearance | Core | With inside and outside roles swapped the AI leaves room and both cars cross the line without contact in each trial. |
| F41 | AI pace | Core | In solo runs with the same car and seed the advanced target speed exceeds the beginner target. |
| F43 | Braking precision | Core | Repeated sector runs show changed braking point dispersion only for the adjusted driver. |
| F44 | Overtaking aggression | Core | Only the aggressive setting attempts a pass through the same gap above the safety minimum. |
| F45 | Defensive moves | Core | Repeated pursuit scenarios yield comparable defensive line counts for each strength setting. |
| F46 | Passing patience | Core | After catching the same slower car the delay before seeking another line varies with patience. |
| F47 | Entry confidence | Core | A cautious driver targets a lower entry speed at the same blind bend. |
| F48 | Steering smoothness | Core | Peak steering rate falls as smoothness increases in the same avoidance task. |
| F50 | Braking errors | Core | Disabling errors removes braking delays and enabling them reproduces delays at the same points for a fixed seed. |
| F51 | Wet pace | Core | AI entry speed targets fall below dry values when rain wets the same sector. |
| F52 | Wear-aware braking | Core | With other conditions fixed the AI brakes earlier on worn tyres than on fresh ones. |
| F54 | Practice snapshots | API | Solo practice restores saved position, velocity and tyre temperatures immediately and competitive sessions reject restore requests. |
| F120 | Point cloud export | API | Reloading timestamped points with their coordinate frame recovers a known wall distance and each return intensity. |
| F121 | Point labels | API | A known wall receives the wall label and disabling labels preserves point count and coordinates. |
| F122 | Range-based avoidance | Core | At 20 Hz scanning and 100 Hz control both enabled and disabled wall returns yield minimum clearance and contact counts. |
| F123 | External stepping | API | The clock holds while idle and a request for 500 steps at 500 Hz advances exactly one second. |


## Off-road and soil mechanics {#group-8}

| ID | Check | Owner | Proposed test |
|---|---|---|---|
| F117 | Deformable ground | Core | Repeated passes deepen ruts in sand while adjacent pavement retains its height. |
