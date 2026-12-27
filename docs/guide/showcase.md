# Unreal Engine 5.9 Showcase

All screenshots below are captured from the **Atami Ghost 6-Car AI Rally** Unreal Engine 5.9 project running `RallyDynamics` on a 13.44 km public-road circuit.

The screenshots show roads adapted from [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright) (ODbL), terrain and distant scenery derived from [elevation data and aerial photographs by the Geospatial Information Authority of Japan](https://maps.gsi.go.jp/development/ichiran.html), and buildings and some road widths adapted from [2023 3D City Model of Atami (City of Atami, MLIT Project PLATEAU)](https://www.geospatial.jp/ckan/dataset/plateau-22205-atami-shi-2023). See the [PLATEAU terms of use](https://www.mlit.go.jp/plateau/site-policy/). The plugin release ZIP excludes the game and geographic data.

## 6-Car AI Battle & Live Telemetry HUD

![6-car AI rally chase camera with live telemetry HUD](/screenshots/showcase-chase-hud.jpg)

Real-time telemetry rendered directly from `FRallyCar` and `FRallyWheel`: vehicle speed (`146 km/h`), RPM & gear (`G4 / 6458 rpm`), G-circle (`0.55G`), 4-wheel surface temperatures, tyre wear bars, and slipstream drag factor.

## Wet Section & Two-Layer Tyre Thermal Buildup

![Wet section and tyre thermal buildup at 0.99G cornering](/screenshots/showcase-wet-thermal.jpg)

Dynamic wetness zone applied via `SetWetness(FromM, ToM, Amount)` combined with high-load cornering (`0.99G`), showing heated tyres (`73–83 °C`) and accelerated wear (`50–72%`).

## High-Speed Street Section & Suspension Queries

![High-speed 166 km/h run along palm-lined street](/screenshots/showcase-duob-course.jpg)

High-speed street segment (`166 km/h`) exercising `track.bin` elevation and sharp curb-step height queries with interpolated 4-wheel poses (`WheelPose`).

## Full 13.44 km 6-Car Race Finish

![Full 13.44 km 6-car race finish results](/screenshots/showcase-race-result.jpg)

Unscripted 6-car finish results over the full 13.44 km circuit, displaying slipstream drag reduction (`-9%`) right at the finish line.
