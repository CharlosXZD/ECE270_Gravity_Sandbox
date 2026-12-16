# Gravity Sandbox

A 2D N-body simulator of the Sun and the six inner planets (Mercury to Saturn), written in C++ with openFrameworks. Click a planet, change its mass, remove it, switch the numerical method, and watch how the rest of the system responds.

Final project for **ECE 270: Computer Methods in ECE** (Fall 2026, University of Michigan-Dearborn, instructor Paul Watta).
Author: Carlos Alberto de la Peña González.

<!-- Add a screenshot: save it as docs/screenshot.png, then delete the comment markers around the next line
![Gravity Sandbox](docs/screenshot.png)
-->

## What it does

- Solves the coupled gravity equations for the Sun and six planets in 2D, in units of AU, years and solar masses (`G = 4 pi^2`).
- Three numerical methods you can switch while running: **Euler**, **velocity Verlet** (default) and **RK4**.
- Live readout of the drift in total energy (`dE/E`) and angular momentum (`dL/L`). Both are conserved in the real system, so the drift shows the error of the method.
- Click a planet to select it, then double or halve its mass, remove it, or restore it. The drawn radius grows with the mass.
- Fading orbit trails in each planet's color, zoom, a movable camera, pause, and speed control.
- Info panel for the selected body: radius, distance from the Sun, speed, angular velocity.
- The window can be resized; the view follows it.

## Controls

| Input | Action |
|---|---|
| Click | Select the nearest body |
| `+` / `-` | Double / halve the selected body's mass |
| `0` / `u` | Remove / restore the selected body |
| `1` `2` `3` | Euler, Verlet, RK4 |
| Space | Pause |
| `[` / `]` | Slower / faster (fewer / more steps per frame) |
| `z` | Switch inner view / outer view |
| `s` / `d` | Zoom in / out |
| Arrow keys | Move the view |
| `c` | Center the view |
| `t` | Soft reset (keeps zoom and speed) |
| `r` | Reset everything |

## Build and run

Requirements: macOS, Xcode, and **openFrameworks 0.12.1 for macOS** ([openframeworks.cc/download](https://openframeworks.cc/download/)).

This repository contains only the project folder. It must sit inside an openFrameworks install, because the project refers to the openFrameworks libraries with relative paths (`OF_PATH = ../../..`):

1. Download and unzip openFrameworks 0.12.1 (`of_v0.12.1_osx_release`).
2. Copy this folder into `of_v0.12.1_osx_release/apps/myApps/`.
3. Open `emptyExample.xcodeproj` in Xcode (the project file keeps its template name).
4. Build and run. The app is created as `bin/FinalProject.app`.

If the build fails with `Command CodeSign failed with a nonzero exit code`, clear the extended attributes on the build output and rebuild:

```bash
xattr -cr bin
```

This happens when the project lives in a cloud-synced folder such as Google Drive. Building from a plain local folder avoids it.

## Project structure

```
src/
  main.cpp          creates the window and starts the app
  ofApp.h / .cpp    application: update, drawing, keyboard and mouse
  simulation.h/.cpp the simulation class, energy, angular momentum, Euler / Verlet / RK4
  body.h / .cpp     one planet or the Sun, with its orbit trail
  physics.h / .cpp  math helpers: mapRange, distance, circularOrbit, accelerations
report_data/        console test programs and data used for the results below
DOCUMENTATION.md    full reference: every function, formulas and where they come from
report/             final report (PDF) and its LaTeX source (zip)
```

The code follows the course constraints: no `std::vector`, `switch`, reference parameters, templates or operator overloading; own `mapRange` instead of `ofMap`; `float` only; fixed-size arrays; core openFrameworks only.

## Results

Measured with the final code by the programs in `report_data/` (`float` precision, baseline taken at t = 0):

| Test | Euler | Velocity Verlet | RK4 |
|---|---|---|---|
| Sun + Earth, 100 yr, h = 0.01: Earth-Sun distance (ideal 1.000 AU) | 6.26 AU | 1.00003 AU | 0.99998 AU |
| Same test: energy drift `dE/E` | 0.854 | 1.1e-5 | -1.4e-5 |
| Convergence order measured | about 0.4 to 0.8 | about 2.0 | about 4.8 and 4.3, then float limit |

Kepler's third law with RK4: Earth 1.0000 yr, Mars 1.8814 yr (both match `a^1.5` to 0.001%). Jupiter measures 11.846 yr against 11.868 yr (0.19% lower); this comes from the start condition ignoring Jupiter's own mass and does not depend on the time step.

Euler gains energy at every step, so its orbits spiral outward. Verlet and RK4 stay at the precision floor of `float` (about 1e-5), which is a limit of the number type, not of the methods.

To reproduce the numbers:

```bash
cd report_data
clang++ -std=c++17 -O1 -I../src test_accuracy.cpp ../src/simulation.cpp ../src/body.cpp ../src/physics.cpp -o test_accuracy
./test_accuracy
```

## Known limitations

- Bodies that fly beyond 100 AU are not marked as ejected; they keep being simulated.
- After a mass change the system is not re-centered, so it can drift slowly (visible with very large changes).
- The zoom key `s` has no lower limit yet.
- There is no minimum window size.

## Changing the masses

Full system, 100 years, h = 0.002 (Verlet), after multiplying Jupiter's mass (details in the report, section 4.4):

- Normal masses: Verlet and RK4 keep every planet on its orbit, with energy drift at the float floor. Euler disrupts the orbits (Mercury reaches 5.6 AU).
- Jupiter removed: stable, but the inner system moves about 0.26 AU in 100 years, because removing a body leaves the rest with net momentum.
- Jupiter x100 (a tenth of the Sun's mass): the inner planets barely move and Saturn is pushed out from 9.6 to 12.4 AU.
- Jupiter x500 and x1000: close encounters eject planets (Mars at x500, Venus at x1000, thrown out to thousands of AU).

## Documentation and report

- [`report/Gravity_Sandbox_Final_Report.pdf`](report/Gravity_Sandbox_Final_Report.pdf): the final project report (statement of the problem, math analysis, program structure, testing and results, discussion, AI use, complete code).
- [`report/Gravity_Sandbox_Final_Report.zip`](report/Gravity_Sandbox_Final_Report.zip): LaTeX source of the report, its figures, and the test programs and data (`extras/`).
- [`DOCUMENTATION.md`](DOCUMENTATION.md): reference for every file and function, with the derivations of each formula and its sources.

## License

Licensed under [Creative Commons Attribution-NonCommercial 4.0 (CC BY-NC 4.0)](LICENSE). You may use, share and modify this project with proper credit to the author, but **not for commercial purposes**. This covers the code, documentation and report in this repository; openFrameworks is a separate work under its own MIT license.

## Use of AI assistance

The program is my own code: I designed it, typed it, built it in Xcode and can explain every function. I used Claude (Anthropic), as already stated in the project proposal, mainly to produce the graphs, the class diagram and the console test programs that generated the data, and for help with bugs: reading my code to point out compile and logic errors (which I then fixed) and diagnosing the Xcode CodeSign error caused by Google Drive. It also made the app icon and a few small edits I asked for (the `int` to `float` change, the panel key text and the app name settings), and it helped draft and format the report from my notes, which I reviewed and edited.

For this repository, Claude also helped draft this README, the `LICENSE` file, and `DOCUMENTATION.md` (the function-by-function reference with the derivations of the formulas). See section 6 of the report for the full statement.
