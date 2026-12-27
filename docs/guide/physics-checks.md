# 64 physics experiments

[Roadmap](/guide/roadmap) · [Live progress](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [Track a check by ID](/guide/tracking)

These are proposed experiments and regression checks. A listed test does not imply that the feature has shipped or passed. IDs identify checks, independent of release order. Numbers describe target conditions for the test configuration and do not establish real-world limits or recommended settings.

## Wheel telemetry and friction {#group-1}

| ID | Check | Proposed test |
|---|---|---|
| P01 | Steady-state cornering symmetry | Increase speed in steps for 6 vehicles on a 50 m circle, log steering angle, lateral acceleration and limit speed, and verify lateral acceleration magnitudes agree within 1% across directions. |
| P05 | Slip onset and grip recovery | Sweep slip ratio up and down and verify that each wheel reports peak force, post-peak decline and recovery after slip ends. |
| P06 | Peak force and cornering stiffness by load | With a 4 kN reference load and sensitivity 0.12, isolate load effects and verify that peak force at 8 kN is 1.76 times that at 4 kN. Measure the small-angle lateral slope separately. |
| P07 | Longitudinal and lateral relaxation lengths | Measure both response distances on the same tire and verify that doubling speed changes the distance to 63% of steady lateral force by at most 5%. |
| P08 | Combined braking and steering slip | In 5 cases per vehicle for 6 vehicles, fix front-left load and lateral slip. In saturation, increase braking and check that lateral force magnitude does not increase and resultant force stays within the limit. |
| P09 | Slip through zero speed | Stop uphill and downhill and transition from forward to reverse, checking slip for divergence and unintended sign changes. |
| P10 | Split-friction braking | Log surface and effective friction per wheel, reverse the wet side to check for yaw reversal, and restore dry conditions to verify the control stopping distance. |
| P18 | Independent cold pressures by axle | Change only rear cold pressure, verify unchanged front pressure before motion and log yaw rate and pressure over time at constant steering. |


## Contact patch and tyre structure {#group-2}

| ID | Check | Proposed test |
|---|---|---|
| P02 | Contact patch adhesion and sliding | Increase lateral slip at constant load and verify that local forces sum to the resultant throughout the transition from partial to full sliding. |
| P12 | Contact length and pressure distribution | Vary inflation pressure at fixed load and verify that contact length changes and integrated contact pressure matches wheel load within 1%. |
| P13 | Carcass lateral flex and twist | Use distinct compression and tension responses, measure lag by frequency and verify that the patch recovers after lateral unloading without growing free oscillations. |
| P14 | Multipoint curb contact | Approach a step head-on and obliquely, log first contact with its leading edge and side, and verify that the 95th percentile of contact error is at most 3 cm and the maximum is at most 8 cm. |
| P15 | Axle compound restrictions | Change front and rear compounds in turn and verify that only the selected axle changes and the API flags prohibited combinations before the event starts. |
| P16 | Surface response to reduced pressure | Apply the same pressure drop on pavement, rock and soil and verify the configured friction changes while unconfigured surfaces retain baseline values. |


## Tyre heat, wear and damage {#group-3}

| ID | Check | Proposed test |
|---|---|---|
| P03 | Friction versus slip speed by temperature | At fixed load, save friction curves against slip speed for cold, optimal and overheated tires and compare them with a control restored to its initial temperature. |
| P04 | Rolling loss and heat balance | Coast without aerodynamic drag and verify that kinetic energy loss matches resistance work within 2% and that heat conversion is counted only once. |
| P11 | Peak slip ratio and force by temperature | Sweep slip ratio at 3 temperatures and verify that both peak slip ratio and peak force match their targets within 2%. |
| P17 | Road-to-tire heat flow | Test 3 tire surface temperatures below, above and equal to road temperature and verify positive, negative and zero heat flow from the road respectively. |
| P19 | Temperatures across 3 tread bands, core and rim | Coast after sustained cornering and verify from all 4 wheel histories that the surface warms immediately and the core responds later. |
| P20 | Heat distribution by camber and toe | Hold camber fixed, vary only toe to verify a change in transverse temperature distribution and mirror the setup to check consistent inner and outer labels. |
| P21 | Friction work and wear scaling | Immediately after equal slip work and before saturation, verify that wear at the baseline 4× setting exceeds wear at the 1× setting by a factor of 4. |
| P22 | Persistent overheating effects | Log overheating duration, equalize normal wear, pressure and temperature, and verify that only the overheated wheel loses peak force until tire replacement. |
| P23 | Wear across and around the tread | Mirror turns at fixed camber and verify corresponding wear bias and agreement between summed sector wear work and the total. |
| P24 | Lockup flat spots and vibration | Lock the tire at repeated and distinct positions and verify that load dips per revolution match the flat spot count and vibration disappears after replacement. |
| P25 | End-of-life grip and warnings | At 0%, 72% and 100% wear on the baseline curve, verify respective multipliers of 1, 0.9352 and 0.75 and match warning onset and clearance to the log. |
| P26 | Impact leaks at low pressure | Test 4 combinations of low or normal pressure with or without a curb and verify leakage only above the threshold with no air mass recovery on reheating. |


## Water and surface evolution {#group-4}

| ID | Check | Proposed test |
|---|---|---|
| P27 | Local air temperature, sunlight and pavement heat | Match ambient conditions, verify a pavement temperature difference between sun and shade and measure grip changes from cooling before snowfall separately from ice effects. |
| P28 | Rain–snow boundary by elevation and temperature | Repeat a profile with rain at low elevation and snow at high elevation, verify the same boundary location and check that dry conditions produce no snow. |
| P29 | Ice and tire chain friction | Toggle chains and verify that friction changes only on icy sections and winter settings clear on switching to a normal route. |
| P30 | Travel time on polished and wet lines | Set up 2 lines whose predicted time ranking reverses in rain and verify that host runs match the predicted choice and direction of the time gap in dry and wet conditions. |
| P31 | Independent rain rendering and surface wetness | With seed 4 in the host, verify identical times and friction after a rendering-only change and a different braking distance after changing surface wetness. |
| P32 | Drainage and lateral force by speed, depth and tread | For each tread setting, cross the same puddle at several speeds and verify that deeper water lowers the onset speed of lateral force loss and zero depth has no effect. |
| P33 | Water pickup and spray output | Vary wheelspin and speed, log spray quantity, measure visibility recovery time in the host and verify zero spray in dry conditions. |
| P34 | Gravel and dust transport by tires and airflow | Save residue and friction maps before and after a lead vehicle passes and verify unchanged untouched sections and more retained gravel than dust under equal conditions. |
| P36 | Rubber debris pickup and friction recovery | Verify that rubber deposited off the line does not exceed tire wear and log the distance each affected wheel needs to regain friction after pickup. |
| P37 | Rubber deposition and surface polishing | Log rubber buildup and polishing separately after repeated passes, verify different dry and wet friction and check that a surface reset restores both states. |
| P38 | Surface water balance | Compare driven and untouched strips at the same time with rain, inflow, drainage, evaporation and traffic enabled, then stop supply and verify nonincreasing total water and nonnegative cells. |
| P39 | Drying from wheelspin heat | Keep initial water and vehicle count fixed, vary only wheelspin and verify that additional evaporation requires no more heat than the tires transfer to the road. |


## Suspension, steering and brakes {#group-5}

| ID | Check | Proposed test |
|---|---|---|
| P40 | Front and rear bump steer | Hold steering fixed and test each axle for wheel heading changes over a one-sided bump and yaw cancellation over symmetric bumps. |
| P41 | Bump stops and chassis torsion | Bottom out soft springs and verify bounded reaction forces beyond the compression limit and traceable elastic energy and damping losses from chassis twist. |
| P42 | Aligning torque and steering feedback | Log aligning torque and output separately, verify opposite feedback signs in left and right turns and zero output on disconnect, stop and exit with a physical wheel, and defer hardware assessment if unavailable. |
| P43 | Speed-sensitive assist and direct steering | Record center and full-lock angles at 0, 30 and 100 km/h and verify identical angles for identical inputs across speeds with assist off. |
| P44 | Auxiliary braking and coolant heat balance | Toggle auxiliary braking on a constant-speed descent and verify that service brake heating falls by the diverted work and coolant heat uptake rises. |
| P45 | Brake bias and handbrake torque | Test 3 cases using the service brake alone, handbrake alone and both together and verify each wheel’s torque against axle and wheel settings. |
| P46 | Duct opening and rim–tire heat transfer | Repeat the same braking sequence at different duct openings, log temperature histories and verify that heat sent from the disc to the rim equals heat received by the rim. |


## Drivetrain, aero and failure {#group-6}

| ID | Check | Proposed test |
|---|---|---|
| P47 | Differential preload, locking and release | At corner exit with one wet wheel, measure preload and locking and release under drive and coast and verify that combined output torque does not exceed input. |
| P48 | Driveshaft torsion and damping | Apply a throttle step, measure shaft twist and response lag and verify that oscillations decay at constant rotational speed. |
| P49 | Full, partial and disengaged clutch states | Lift off at the same initial rpm in each state, log partial engagement torque and verify zero wheel drive torque when disengaged and deceleration when engaged. |
| P50 | Shift thresholds and coasting during disengagement | Hold near each shift threshold for 5 seconds, log coasting and verify no gear hunting or automatic shifts in manual mode. |
| P51 | Wake effects on intake pressure and drag | Toggle a lead vehicle at fixed rpm and airspeed, log intake-related drive torque changes separately from drag and verify no intake correction on electric vehicles. |
| P52 | Ride height, wing incidence, stall and center of pressure | Sweep ride height and wing incidence independently and compare front and rear downforce and yaw and pitch moments to distinguish stall from center-of-pressure movement. |
| P53 | Aerodynamic shielding between components | Add and remove a forward component and verify that only the downstream component’s dynamic pressure changes and lead-vehicle wake is zero in solo runs. |
| P54 | Throttle, engine speed and engine braking | Sweep from closed to full throttle at 3 engine speeds and verify the zero-torque throttle position and full-throttle torque against the configured curves. |
| P55 | Mixture effects on power, exhaust temperature and boost | Vary only mixture at fixed throttle and verify that each multiplier affects its assigned power, exhaust temperature or boost channel and electric drive force stays unchanged. |
| P56 | Oil and coolant temperatures and thermostat operation | Log thermostat opening and closing times and heat flow during warmup from cold and subsequent cooling and verify zero combustion heat input with the engine off. |
| P57 | Life loss from overspeed and overheating | Run for equal durations above and below each threshold and verify that wear increases only above it and disabled failures never force retirement. |
| P58 | Permanent deformation and mechanical damage | Repeat impacts at matching speed and angle and verify reproducible residual deformation with unchanged steering and power in cosmetic-only mode. |
| P59 | Failure propagation and repairability | Trigger failures in both directions for one-way and independent component pairs and verify configured propagation and repair eligibility with no duplicate events or residual faults after repair. |


## Off-road and soil mechanics {#group-8}

| ID | Check | Proposed test |
|---|---|---|
| P35 | Ruts and side ridges | Measure rut and ridge profiles after 6 passes along one line and verify that disabling lateral soil transport prevents ridge formation. |
| P60 | Mud over hard surfaces and wheelspin resistance | Vary mud thickness and wheelspin independently, measure resistance and verify that zero thickness reproduces baseline pavement results. |
| P61 | Tire friction tables by surface material | Use the same tire on 4 surfaces spanning pavement, soil, rock and mud and verify each wheel’s contact material and friction against the configuration. |
| P62 | Sinkage by footprint geometry and bearing capacity | Test 2 footprints with equal load and area but different perimeters and verify that sinkage matches the selected soil model’s predictions. |
| P63 | Unequal ground support and yaw | Swap left and right ground conditions and verify reversed signs for differential sinkage and yaw and zero sinkage on rigid ground. |
| P64 | Soil particle balance in a bounded region | In a single-wheel test, reconcile initial and final particle counts in the region with outflow and verify that the particle solver stays off in standard mode. |
