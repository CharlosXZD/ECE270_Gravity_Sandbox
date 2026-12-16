# Gravity Sandbox: Project Documentation

ECE 270, Computer Methods in ECE I, University of Michigan-Dearborn, Fall 2026 (instructor: Paul Watta).
A 2D N-body simulator of the Sun and six planets, written in C++ with openFrameworks 0.12.1 (Xcode, macOS).

This file describes everything in the project: what it does, how the physics works, every file and function, every key, how it was checked, and how AI help was used.

---

## 1. What the program does

The program simulates the Sun, Mercury, Venus, Earth, Mars, Jupiter and Saturn pulling on each other with Newtonian gravity, and draws them live.

You can:

- watch the planets orbit, with fading trails in each planet's own color;
- click a body to select it, and read its mass, size, distance, speed and angular velocity;
- double or halve its mass (the drawn size grows and shrinks with the mass);
- remove a body and bring it back;
- switch between three numerical methods (Euler, Verlet, RK4) and compare their accuracy live;
- pause, slow down, speed up, zoom and move the view;
- see the energy and angular momentum drift on screen, which shows how good the current method is.

---

## 2. Units and constants

The program uses astronomical units, so the numbers stay small and the physics is clean.

| Quantity | Unit |
|---|---|
| Length | AU (astronomical unit, Earth-Sun distance) |
| Time | years |
| Mass | solar masses (the Sun is 1) |

With these units, `G = 4*pi^2 = 39.478418`. Earth then orbits at `2*pi` AU/yr, and Kepler's third law reads `T^2 = a^3`.

| Name | Value | File | Meaning |
|---|---|---|---|
| `GRAV` | `39.478418f` | physics.h | Gravitational constant in these units |
| `EPS` | `0.0001f` | physics.h | Softening length. Keeps the force finite when two bodies get extremely close |
| `MAX_BODIES` | 8 | simulation.h | Size of the body array. 7 slots are used (Sun and six planets) |
| `TRAIL_MAX` | 400 | body.h | Number of trail points kept per body |

All numbers are `float`, not `double`. A float holds about 7 digits, which sets a floor of about 1e-5 for the energy drift of the accurate methods. That is a float limit, not a bug.

---

## 3. The physics

### 3.1 Acceleration

For body `i`, the acceleration from all the other active bodies `j` is:

```
a_i = sum over j != i of   G * m_j * (r_j - r_i) / ( |r_j - r_i|^2 + eps^2 )^(3/2)
```

`eps` is the softening. The code computes the cube with `d3 = d2 * sqrt(d2)`, where `d2 = dx*dx + dy*dy + EPS*EPS`.

Removed (inactive) bodies are skipped, so they neither feel nor cause any force.

### 3.2 Circular orbit start

Each planet starts on a circular orbit around a Sun of mass 1:

```
v = sqrt( G * 1 / r )
x = r*cos(angle),  y = r*sin(angle)
vx = -v*sin(angle),  vy = +v*cos(angle)      (velocity is perpendicular to the radius)
```

The six planets start at the angles `0.4 + 1.9*k` radians (`k` = 0 to 5), so they do not line up.

### 3.3 Center of mass

After placing every body, the program removes the net motion of the whole system. It computes the mass-weighted average position and velocity of the active bodies, and subtracts them from every body. The system stays centered on (0, 0) and does not drift across the screen.

### 3.4 The three integrators

All three advance the system by one time step `h` (default `0.002` years).

**Euler.** Move with the old velocity, then update the velocity.
```
x = x + h*vx
v = v + h*a
```
First order. Simple, but it gains energy, so orbits spiral outward.

**Velocity Verlet.** Half kick, drift, recompute acceleration, half kick.
```
v = v + (h/2)*a
x = x + h*v
a = a(x)            (accelerations again, at the new positions)
v = v + (h/2)*a
```
Second order. Energy error stays bounded and oscillates. This is the default method.

**RK4 (Runge-Kutta 4).** Four looks at the slope, combined with weights 1, 2, 2, 1 over 6.
```
a1 = a(x0)                 x2 = x0 + h/2*v0     v2 = v0 + h/2*a1
a2 = a(x2)                 x3 = x0 + h/2*v2     v3 = v0 + h/2*a2
a3 = a(x3)                 x4 = x0 + h*v3       v4 = v0 + h*a3
a4 = a(x4)
x = x0 + h/6 * (v0 + 2*v2 + 2*v3 + v4)
v = v0 + h/6 * (a1 + 2*a2 + 2*a3 + a4)
```
Fourth order. Most accurate per step, but four force evaluations per step.

### 3.5 Conserved quantities

Two quantities should stay constant in an isolated system, so their drift measures numerical error.

```
E = sum( 0.5 * m * v^2 )  -  sum over pairs i<j of ( G * m_i * m_j / d_ij )
L = sum( m * (x*vy - y*vx) )
```

The readout shows `dE/E = (E - E0) / |E0|` and `dL/L = (L - L0) / |L0|`, where `E0` and `L0` are the values saved at the start (the "baseline").

The baseline is restarted whenever you change a mass, remove a body or restore one, because those actions legitimately change the energy.

### 3.6 Where each formula comes from and how it became code

This section follows each formula from its origin, through the algebra, to the lines in the program. The formulas are standard textbook results. The explanations were written with the help of the AI assistant (see section 14). The names in the "Source" lines are the standard references for each result. Check them against your course notes and library before citing them in a report.

#### a) Gravitational acceleration

**Source:** Newton's law of universal gravitation (Newton, *Principia*, 1687).

**Starting equation.** The force on body `i` from body `j`, with distance `d` between them, has size

```
F = G * m_i * m_j / d^2
```

and points from `i` toward `j`.

**Step 1: acceleration, not force.** Newton's second law says `a = F / m`, so the mass of body `i` cancels:

```
a_i = G * m_j / d^2        (size of the acceleration)
```

**Step 2: give it a direction.** The vector from `i` to `j` is `(dx, dy) = (x_j - x_i, y_j - y_i)`. Its length is `d`. Dividing a vector by its length gives a unit vector (length 1), so the direction is `(dx, dy) / d`. Multiplying size by direction:

```
a_i = G * m_j / d^2  *  (dx, dy) / d  =  G * m_j * (dx, dy) / d^3
```

That is why the code divides by `d` cubed, not squared. The extra `d` is the one hidden in the direction vector.

**Step 3: add all the other bodies.** Accelerations from different bodies simply add, so the code has a loop over `j` that accumulates.

**Step 4: softening.** If two bodies get extremely close, `d` approaches 0 and the acceleration blows up. The fix is to replace `d^2` with `d^2 + eps^2`, where `eps` is a tiny length (`EPS = 0.0001`). This idea is called Plummer softening (Plummer, 1911; widely used in N-body codes). For normal distances it changes nothing.

**In the code** (physics.cpp, `accelerations`):

```cpp
float dx = x[j] - x[i],  dy = y[j] - y[i];     // the vector from i to j
float d2 = dx*dx + dy*dy + EPS*EPS;            // d^2 + eps^2
float d3 = d2 * sqrt(d2);                      // (d^2 + eps^2)^(3/2)
ax[i] = ax[i] + GRAV * m[j] * dx / d3;         // G * m_j * dx / d^3, summed over j
ay[i] = ay[i] + GRAV * m[j] * dy / d3;
```

`d2 * sqrt(d2)` is `(d2)^1 * (d2)^(1/2) = (d2)^(3/2)`, which avoids calling a slower power function.

#### b) The value of G in our units

**Source:** Kepler's third law (Kepler, 1619), derived from Newton's law.

For a circular orbit, gravity provides the centripetal acceleration:

```
v^2 / r = G*M / r^2          and          v = 2*pi*r / T
```

Substituting the second into the first:

```
(2*pi*r/T)^2 / r = G*M / r^2     ->     T^2 = 4*pi^2 * r^3 / (G*M)
```

Now choose units where Earth has `r = 1 AU`, `T = 1 year` and the Sun has `M = 1`. Then `1 = 4*pi^2 / G`, so

```
G = 4*pi^2 = 39.478418...
```

**In the code** (physics.h): `#define GRAV 39.478418f`. In these units Kepler's law becomes `T^2 = a^3`, which is what the planned period checks use.

#### c) The starting circular orbit

**Source:** the same centripetal balance as above.

From `v^2 / r = G*M / r^2` the speed is `v = sqrt(G*M / r)`. With the Sun's mass `M = 1`, `v = sqrt(GRAV / r)`.

The position at angle `a` is `(r*cos a, r*sin a)`. The velocity must be perpendicular to the radius. Turning the direction `(cos a, sin a)` by 90 degrees counter-clockwise gives `(-sin a, cos a)`, so the velocity is `v` times that.

**In the code** (physics.cpp, `circularOrbit`):

```cpp
float v = sqrt((GRAV * 1)/r);
*x  = r * cos(angle);     *y  = r * sin(angle);
*vx = -v * sin(angle);    *vy =  v * cos(angle);
```

The Sun (`r = 0`) is handled separately in `addBody`, because `sqrt(GRAV / 0)` is infinite.

#### d) Center of mass

**Source:** the standard definition of the center of mass and its velocity.

```
X_cm = sum(m_i * x_i) / sum(m_i)          V_cm = sum(m_i * v_i) / sum(m_i)
```

Subtracting `X_cm` and `V_cm` from every body puts the system in its own center-of-mass frame, where the total momentum is zero and the whole system does not drift away.

**In the code** (simulation.cpp, `centerOfMass`): one loop adds up `total`, `cx`, `cy`, `cvx`, `cvy` (each body's value times its mass), a division by `total`, and a second loop that subtracts the results from every active body. The division is guarded with `if(total > 0)`.

#### e) From the physics to a computer step

Newton's second law is a second-order equation, `x'' = a(x)`. We rewrite it as two first-order equations, which is the form all three integrators use:

```
dx/dt = v          dv/dt = a(x)
```

A numerical method turns "how things change continuously" into "how much changes in one small step `h`".

**Euler method** (Euler, 1768). Keep only the first-order term of the Taylor series:

```
x(t+h) = x(t) + h * v(t)         v(t+h) = v(t) + h * a(t)
```

In the code (`stepEuler`), the position is updated first using the old velocity, then the velocity. If the velocity were updated first, the method would be a different one (semi-implicit Euler):

```cpp
x  = x  + h * vx;      y  = y  + h * vy;
vx = vx + h * ax[i];   vy = vy + h * ay[i];
```

**Velocity Verlet** (Verlet, 1967; velocity form by Swope et al., 1982). Keep the second-order term of the Taylor series for the position, and average the old and new acceleration for the velocity:

```
x(t+h) = x + h*v + (h^2/2)*a(t)
v(t+h) = v + (h/2) * ( a(t) + a(t+h) )
```

Split into three moves so it needs only one new acceleration per step:

```
half kick:  v_half = v + (h/2) * a(t)
drift:      x_new  = x + h * v_half        ( = x + h*v + (h^2/2)*a, the first equation )
recompute:  a(t+h) at x_new
half kick:  v_new  = v_half + (h/2) * a(t+h)   ( = the second equation )
```

In the code (`stepVerlet`) this is the order: compute `a`, half kick, drift, copy the new positions, compute `a` again, second half kick. The order matters. An early version moved the bodies before the first kick and gave a 5.43 AU orbit instead of 1.00000 AU.

**Runge-Kutta 4** (Runge, 1895; Kutta, 1901). Sample the slope at four points in the step and combine them with the weights 1, 2, 2, 1, divided by 6. The weights come from Simpson's rule for integrals. For `x' = v`, `v' = a(x)`:

```
look 1: slope of x is v0,            slope of v is a1 = a(x0)
look 2: x at the midpoint using look 1:   x0 + (h/2)*v0   ->  a2 = a(...)   and  v2 = v0 + (h/2)*a1
look 3: x at the midpoint using look 2:   x0 + (h/2)*v2   ->  a3 = a(...)   and  v3 = v0 + (h/2)*a2
look 4: x at the end using look 3:        x0 + h*v3       ->  a4 = a(...)   and  v4 = v0 + h*a3

x_new = x0 + (h/6) * ( v0 + 2*v2 + 2*v3 + v4 )
v_new = v0 + (h/6) * ( a1 + 2*a2 + 2*a3 + a4 )
```

In the code (`stepRK4`), `v2`, `v3`, `v4` are the velocities used as the position slopes at looks 2, 3 and 4, and `a1` to `a4` are the four accelerations, each from a call to `accelerations` at a temporary position array `px`, `py`. The original state `x0`, `vx0` is kept untouched until the last loop writes the answer.

**Why three methods.** Euler is first order (error shrinks about 2x when `h` is halved), Verlet second order (about 4x) and RK4 fourth order (about 16x). The results in section 9 show the difference.

#### f) Energy and angular momentum

**Source:** conservation of energy and of angular momentum in an isolated gravitating system (standard classical mechanics).

```
E = sum( (1/2) * m * v^2 )   -   sum over pairs i<j of ( G * m_i * m_j / d_ij )
L = sum( m * (x*vy - y*vx) )
```

The first sum is kinetic energy. The second is the gravitational potential energy of each *pair*, which is negative. The condition `j = i+1` in the inner loop counts each pair once. `x*vy - y*vx` is the z-component of the cross product `r x v`, the angular momentum per unit mass.

**In the code** (simulation.cpp):

```cpp
E = E + 0.5 * bodies[i].mass * (bodies[i].vx*bodies[i].vx + bodies[i].vy*bodies[i].vy);
E = E - GRAV * bodies[i].mass * bodies[j].mass / distance(bodies[i].x, bodies[i].y, bodies[j].x, bodies[j].y);
L = L + bodies[i].mass * (bodies[i].x * bodies[i].vy - bodies[i].y * bodies[i].vx);
```

Both loops skip bodies with `active == 0`. The potential uses the plain distance, while the force uses the softened distance. The difference is far below the float precision for normal distances.

**The drift measure.** The relative change, `(E - E0) / |E0|`, makes the number independent of the size of the energy. The absolute value in the denominator keeps the sign meaningful: positive means the energy went up, even though `E0` itself is negative.

#### g) Angular velocity shown in the panel

Angular momentum per unit mass is `L/m = r^2 * omega`, so

```
omega = (dx*dvy - dy*dvx) / (dx^2 + dy^2)
```

where `dx, dy, dvx, dvy` are the body's position and velocity **relative to the Sun**. In the code the denominator is written `dist*dist`. Check: for Earth, `r = 1` and `v = 2*pi`, so `omega = 2*pi` rad/yr, one full turn per year.

#### h) Converting AU to pixels (`mapRange`)

**Source:** linear interpolation.

To convert a value `v` in the range [a1, b1] to the range [a2, b2]:

```
t = (v - a1) / (b1 - a1)         (how far along the first range, from 0 to 1)
result = a2 + t * (b2 - a2)      (the same fraction along the second range)
```

For `toPixelX`, the AU range is the left and right edges of the view, and the pixel range is `0` to `W`. The half-width in AU is `R * W / H`, which keeps the pixels square, because the view is `W/H` times wider than it is tall. For `toPixelY`, the pixel range is written backwards (`H` to `0`) to flip the axis, because screen y grows downward. Adding `camX` and `camY` to the edges moves the view.

#### i) Drawn radius from mass

A ball of fixed density has volume `(4/3)*pi*r^3`, which is proportional to its mass. So `r` grows with the cube root of the mass:

```
r = r_base * (m / m0)^(1/3)
```

**In the code:** `r = radius[i] * pow(ratio, 1.0/3.0);`. The decimals in `1.0/3.0` matter. In C++, `1/3` between two integers is 0.

#### j) The simulation speed readout

Each frame advances the simulation by `substeps * h` years. The frame rate (frames per real second) comes from openFrameworks. So

```
years per real second = substeps * h * frame rate
```

#### k) Summary: equation to code

| Result | Where it is in the code |
|---|---|
| `a = G*m_j*(dx,dy)/(d^2+eps^2)^(3/2)` | `accelerations` in physics.cpp |
| `G = 4*pi^2` | `GRAV` in physics.h |
| `v = sqrt(G*M/r)`, perpendicular to the radius | `circularOrbit` in physics.cpp |
| `X_cm`, `V_cm` | `simulation::centerOfMass` |
| Euler | `stepEuler` |
| Velocity Verlet | `stepVerlet` |
| RK4 | `stepRK4` |
| `E`, `L` | `simulation::totalEnergy`, `simulation::angularMomentum` |
| `omega = L/(m r^2)` | `drawPanel`, variable `omega` |
| Linear interpolation | `mapRange` in physics.cpp, used by `toPixelX/Y` and the trail alpha |
| `r ~ m^(1/3)` | `drawBodies`, variable `r` |

#### l) Sources

The names and years below are the standard references for each idea. Look them up in your course material before citing any of them.

- I. Newton, *Philosophiae Naturalis Principia Mathematica* (1687): gravity and the laws of motion.
- J. Kepler, *Harmonices Mundi* (1619): the third law, `T^2 = a^3`.
- L. Euler, *Institutiones Calculi Integralis* (1768): the Euler method.
- L. Verlet, "Computer experiments on classical fluids. I," *Physical Review* 159, 98 (1967), and W. C. Swope, H. C. Andersen, P. H. Berens, K. R. Wilson, *Journal of Chemical Physics* 76, 637 (1982): Verlet and velocity Verlet.
- C. Runge (1895) and W. Kutta (1901): the Runge-Kutta methods.
- H. C. Plummer, *Monthly Notices of the Royal Astronomical Society* 71, 460 (1911): the softened potential.
- W. H. Press et al., *Numerical Recipes*, and N. Giordano and H. Nakanishi, *Computational Physics*: textbook treatments of the integrators.
- The project briefing from the instructor and the course notes, for the constants and the build order.

---

## 4. File structure

```
Final Project/
  DOCUMENTATION.md      this file
  src/
    main.cpp            creates the window (1000 x 640 at start) and starts the app
    ofApp.h / ofApp.cpp the application: setup, update, drawing, keys, mouse
    simulation.h / .cpp the simulation class, energy, and the three integrators
    body.h / .cpp       the body class (one planet or the Sun) and its trail
    physics.h / .cpp    free math functions: distance, mapRange, circularOrbit, accelerations
  bin/                  build output (FinalProject.app)
  Project.xcconfig      Xcode settings: app name and icon
  icon.png, MyApp.icns  the app icon (source image and macOS icon file)
  MyIcon.iconset/       the icon at the sizes used to make MyApp.icns
```

Dependencies: `ofApp` uses `simulation`; `simulation` uses `body` and the functions in `physics`.

---

## 5. Every file and function

### 5.1 physics.h / physics.cpp (free functions)

| Function | What it does |
|---|---|
| `float distance(float x1, float y1, float x2, float y2)` | Straight-line distance between two points: `sqrt((x2-x1)^2 + (y2-y1)^2)` |
| `float mapRange(float v, float a1, float b1, float a2, float b2)` | Converts `v` from range [a1, b1] to range [a2, b2] linearly: `t = (v-a1)/(b1-a1)`, result `a2 + t*(b2-a2)`. Our own replacement for `ofMap` |
| `void circularOrbit(float r, float angle, float *x, float *y, float *vx, float *vy)` | Writes the position and circular-orbit velocity for radius `r` and angle `angle` into the four pointers |
| `void accelerations(int n, float m[], int act[], float x[], float y[], float ax[], float ay[])` | Fills `ax[]` and `ay[]` with the gravitational acceleration of every active body, using the formula in 3.1 |

`circularOrbit` returns four results, so it uses pointers. The array parameters of `accelerations` are passed without `&`, as arrays always are.

### 5.2 body.h / body.cpp (class `body`)

One `body` is the Sun or one planet.

| Member | Meaning |
|---|---|
| `string name` | Display name |
| `float mass` | Current mass (solar masses). Changes when you press `+` or `-` |
| `float mass0` | Original mass, kept so a body can be restored and so the drawn size can be scaled |
| `float r0` | Orbital radius in AU at the start. The Sun has 0. Used by `restoreBody` |
| `float x, y, vx, vy` | Position (AU) and velocity (AU/yr) |
| `int active` | 1 = in the simulation, 0 = removed |
| `float trailX[400], trailY[400]` | The last positions, in AU |
| `int trailCount` | How many trail slots hold real points |

| Function | What it does |
|---|---|
| `body()` | Constructor. Sets everything to 0 or empty |
| `void addTrailPoint()` | Saves the current `x, y` at the end of the trail. If the trail already has 400 points, it first shifts every point back by one, dropping the oldest |

Trails are stored in AU, not pixels, so they stay correct when you zoom or move the view.

### 5.3 simulation.h / simulation.cpp (class `simulation`)

| Member | Meaning |
|---|---|
| `body bodies[MAX_BODIES]` | The body array |
| `int n` | How many slots are in use |
| `int method` | 1 = Euler, 2 = Verlet, 3 = RK4 |
| `float time` | Simulated time in years |

| Function | What it does |
|---|---|
| `simulation()` | Constructor: `n = 0`, `method = 2` (Verlet), `time = 0` |
| `addBody(name, mass, r, angle)` | Fills the next free slot. If `r == 0` (the Sun) the body sits at the origin at rest. Otherwise it is placed on a circular orbit with `circularOrbit`. Also stores `mass0`, `r0`, and sets `active = 1`, `trailCount = 0`. Does nothing if all 8 slots are full |
| `setMass(i, mass)` | Sets body `i`'s mass |
| `removeBody(i)` | Sets `active = 0`. The body freezes in place and drops out of every loop. The mass is kept |
| `restoreBody(i)` | Only acts if the body is currently removed. Resets `mass` to `mass0`, clears the trail, sets `active = 1`. A planet is put back on a circular orbit at radius `r0`, at its old angle (`atan2(y, x)`). The Sun (`r0 == 0`) is put back at the origin at rest, because `circularOrbit` would divide by zero |
| `centerOfMass()` | Subtracts the mass-weighted average position and velocity from every active body (see 3.3) |
| `step(h)` | Calls the integrator for the current `method`, and adds `h` to `time` |
| `totalEnergy()` | Kinetic plus potential energy of the active bodies (see 3.5) |
| `angularMomentum()` | Total `m*(x*vy - y*vx)` of the active bodies |

The three integrators are free functions that take a pointer to the simulation:

| Function | Method |
|---|---|
| `stepEuler(simulation *s, float h)` | Euler |
| `stepVerlet(simulation *s, float h)` | Velocity Verlet |
| `stepRK4(simulation *s, float h)` | Runge-Kutta 4 |

Each one copies masses, positions and active flags into local arrays, calls `accelerations`, and writes the new state back only for active bodies.

### 5.4 main.cpp

Creates a 1000 x 640 window and runs `ofApp`. The window can be resized (see 6.5).

### 5.5 ofApp.h / ofApp.cpp (the application)

**Member variables**

| Variable | Meaning |
|---|---|
| `simulation simFinal` | The simulation being shown. (`sim` is declared but not used) |
| `int selected` | Index of the selected body |
| `float R` | View half-height in AU. Smaller R = more zoomed in |
| `float W, H` | Size of the simulation view in pixels: window width minus 300, and window height (700 x 640 at start) |
| `float camX, camY` | The AU position at the center of the view |
| `float h` | Time step in years (0.002) |
| `int substeps` | Number of steps per frame (default 8) |
| `int paused` | 1 = paused |
| `float E0, L0` | Baseline energy and angular momentum |
| `float px[], py[]` | Pixel position of each body, stored when drawn. Used by the mouse |
| `ofColor bodyColor[]` | Color of each body (also its trail color) |
| `float radius[]` | Base drawn radius of each body, in pixels |
| `float drawRadius[]` | Radius actually drawn this frame, after mass scaling. Shown in the panel |

**Functions**

| Function | What it does |
|---|---|
| `resetAll()` | Full reset: sets `R = 12`, `substeps = 8`, `h`, camera to (0,0), method Verlet, `time = 0`, `selected = 0`, not paused. Rebuilds the Sun and six planets, sets colors and radii, calls `centerOfMass()`, saves `E0` and `L0` |
| `softReset()` | Same rebuild, but keeps the current zoom `R` and `substeps` |
| `setup()` | Calls `resetAll()`, sets the window title, black background |
| `update()` | Sets `W` and `H` from the current window size (also while paused). Then, if not paused: runs `substeps` steps of size `h`, then adds one trail point to every active body |
| `draw()` | Draws in this order: bodies and trails, the readout, then the side panel. The panel is drawn last so it covers anything that goes past x = W |
| `drawBodies()` | For each active body: converts its position to pixels, computes the drawn radius, draws the circle, draws the white selection ring, and draws the fading trail |
| `drawReadout()` | Text on the black area (see 7.1) |
| `drawPanel()` | The side panel (see 7.2) |
| `toPixelX(x)`, `toPixelY(y)` | Convert AU to pixels (see 6.1) |
| `keyPressed(key)` | All keyboard controls (see 8) |
| `mousePressed(x, y, button)` | Selects the nearest active body within 18 pixels of the click |

The remaining openFrameworks callbacks (`keyReleased`, `mouseMoved`, and so on) are empty.

---

## 6. How the drawing works

### 6.1 AU to pixels

The simulation view is `W` x `H` pixels (700 x 640 at start). The view is centered on `(camX, camY)` and is `R` AU tall.

```
x_px = mapRange(x, camX - R*W/H, camX + R*W/H, 0, W)
y_px = mapRange(y, camY - R,     camY + R,     H, 0)
```

The y mapping is flipped (`H` to `0`) because screen y points down while physical y points up. The `W/H` factor keeps the aspect ratio so circles stay circles.

With the camera at (0, 0), a body at the origin lands at pixel `(W/2, H/2)`, which is (350, 320) at the starting size.

### 6.2 Colors and sizes

| Body | Color (r, g, b) | Base radius (px) |
|---|---|---|
| Sun | 255, 220, 0 | 10 |
| Mercury | 170, 170, 170 | 3 |
| Venus | 230, 190, 120 | 4 |
| Earth | 70, 130, 255 | 4 |
| Mars | 220, 80, 50 | 3 |
| Jupiter | 210, 150, 100 | 8 |
| Saturn | 235, 215, 150 | 7 |

Real planetary sizes cannot be drawn to scale (the Sun is about 109 times wider than Earth). These are a simple visual scale. The planet masses used in the physics are the real ones.

### 6.3 Radius grows with mass

A body's drawn radius is its base radius times the cube root of its mass change:

```
r = radius[i] * (mass / mass0)^(1/3)
r is then limited to the range 2 ... 40 pixels
```

The cube root treats the body as a ball (volume grows with mass). It keeps the growth gentle: a mass 8 times larger gives a radius 2 times larger, and 1000 times gives 10 times. The limits stop a very heavy body from covering the screen and a very light one from disappearing. The stored base `radius[i]` is never changed. The selection ring is drawn at `r + 4`.

### 6.4 Trails

Each frame adds one point per active body. A trail keeps the last 400 points. The line segments are drawn with an alpha that grows from 0 (oldest) to 200 (newest), so the tail fades. The trail color is the body's color. A removed body's trail stays on screen until it is restored (which clears it) or the sim is reset.

### 6.5 Window resizing

The side panel always stays 300 pixels wide and the simulation view takes the rest of the window. `update()` recomputes the view size every frame, and `resetAll()` and `softReset()` use the same two lines:

```cpp
W = ofGetWidth() - 300;
H = ofGetHeight();
```

Everything positioned from `W` and `H` follows the window:

- `toPixelX/Y` map the view onto the new size. Because the horizontal range uses `W / H`, orbits stay round.
- The panel background is `ofDrawRectangle(W, 0, 300, H)` and its text starts at `W + 15`.
- The orange "removed or ejected" line is drawn at `H - 20`.
- Mouse selection still works, because it uses the stored pixel positions `px[]` and `py[]`.

Body radii are in pixels, so they do not grow with the window. In a short window the bottom of the panel text is cut off.

---

## 7. On-screen information

### 7.1 Readout (top left and bottom left, white text on black)

```
t = <years> yr   <method>   h = <step>
dE/E = <value>   dL/L = <value>
Sim speed: <years per real second> yr/s
Substeps:  <n>  (<years per frame> yr/frame)
```

- `dE/E` and `dL/L` are the relative drift of energy and angular momentum since the baseline.
- Sim speed is `substeps * h * frame rate`, using the frame rate openFrameworks measures. It shows 0 when paused.
- At the bottom left, in orange: `removed or ejected: <names>`, listing every inactive body.

### 7.2 Panel (right, 300 px wide)

- `Selected: <name>` and its mass in solar masses.
- The list of controls (section 8).
- An Info block for the selected body:

| Line | How it is computed |
|---|---|
| Radius | `drawRadius[selected]`, in pixels |
| Distance | `distance` from the selected body to the Sun (`bodies[0]`), in AU |
| Speed | Length of the velocity relative to the Sun, `sqrt(dvx^2 + dvy^2)`, in AU/yr |
| Ang. vel | `(dx*dvy - dy*dvx) / dist^2`, in rad/yr. It is 0 for the Sun to avoid a divide by zero |

Reference values at the start (circular orbits): Earth about 1.000 AU, 6.283 AU/yr, 6.283 rad/yr. Jupiter 5.203 AU, 2.755 AU/yr, 0.529 rad/yr.

---

## 8. Controls

| Input | Action |
|---|---|
| Click | Select the nearest active body within 18 px |
| `+` (or `=`) / `-` | Double / halve the selected body's mass. Restarts the energy baseline |
| `0` | Remove the selected body. Restarts the baseline |
| `u` | Restore the selected body (only if it was removed). Restarts the baseline |
| `1` / `2` / `3` | Switch to Euler / Verlet / RK4 |
| Space | Pause / resume |
| `[` / `]` | Fewer / more substeps per frame (1 to 40), so slower / faster |
| `z` | Toggle between the inner view (R = 1.8) and the outer view (R = 10.8) |
| `s` / `d` | Zoom in / zoom out |
| Arrow keys | Move the view (10% of the screen height per press) |
| `c` | Center the view on (0, 0) |
| `t` | Soft reset: rebuild the system but keep the current zoom and speed |
| `r` | Full reset |

---

## 9. Verification results

All values below were measured with the code in this project.

### 9.1 Sun and Earth, h = 0.01, 10000 steps (100 years)

The distance should stay at 1.000 AU for a circular orbit.

| Method | Earth-Sun distance (AU) | dE/E | dL/L |
|---|---|---|---|
| Euler | 6.261 | 0.854 | 1.449 |
| Verlet | 1.000027 | 1.09e-05 | 5.4e-06 |
| RK4 | 0.999983 | -1.42e-05 | -7.1e-06 |

Euler gains 85% in energy and the orbit spirals out to 6.3 AU. Verlet and RK4 keep the energy within about 1e-5, which is the float limit. (Re-measured with the final code and the baseline saved at t = 0; programs and data are in `report_data/`.)

### 9.2 Other checks

- `accelerations`: with three bodies (m = 1 at (0,0); m = 2 at (1,0); a removed m = 5), the accelerations were 78.957, -39.478 and 0, matching the hand calculation.
- Removing and restoring Jupiter: it returned at exactly r = 5.203 AU with the circular speed 2.755 AU/yr.
- Restoring the Sun gives x = y = vx = vy = 0, not infinity.
- Pressing `u` on a body that was never removed leaves it unchanged.

### 9.3 Kepler periods and convergence (RK4 and the other methods)

Measured with the final code (`report_data/test_accuracy.cpp`):

| Planet | Measured T (yr) | Predicted `a^1.5` (yr) | Difference |
|---|---|---|---|
| Earth | 1.0000 | 1.0000 | -0.001% |
| Mars | 1.8814 | 1.8814 | -0.001% |
| Jupiter | 11.8456 | 11.8681 | -0.19% |

Jupiter's difference does not depend on `h`. The start speed uses the Sun's mass only, so Jupiter starts slightly slower than the true circular speed and its orbit is a slightly smaller ellipse; `T = a^1.5 (1 - 2m)` with `m = 9.5e-4` gives -0.19%.

Convergence (Earth position error after one year, Sun and Earth, h halved from 0.1): Verlet has `p` of about 2.0 at every halving. RK4 has `p` of about 4.8 and 4.3 for the first two halvings, then flattens near 3e-5 to 5e-5 AU (float limit). Euler's `p` rises from 0.4 to 0.76. The full table is in `REPORT_MATERIALS.md` section 8.5.

Scenarios over 100 years with the full system (h = 0.002): the normal system keeps `|dE/E|` below 1.5e-5 with Verlet or RK4; with Jupiter removed it stays stable but the whole system drifts (net momentum); with Jupiter x1000 the whole system drifts (net momentum) and Venus is ejected to thousands of AU. The ejection check is still not implemented.

---

## 10. Known issues and possible additions

1. **Zoom can reach zero.** In `keyPressed`, the `s` key reduces `R` by 1, and by 0.5 once `R` is 1 or less, with no lower limit. Pressing it repeatedly makes `R` reach 0 and go negative, which makes the pixel mapping divide by zero. It needs a minimum, such as only reducing `R` while `R > 0.5`.
2. **Ejection is not implemented.** A body farther than 100 AU is supposed to be marked ejected and skipped. At present a body that flies far away keeps being simulated.
3. **Unused member.** `sim` in `ofApp.h` is never used. Only `simFinal` is.
4. **Duplicate code.** `resetAll()` and `softReset()` repeat the same body-building lines. `resetAll()` could call `softReset()` and then set `R` and `substeps`.
5. **Restoring after a Sun mass change.** `restoreBody` assumes the Sun has mass 1, so a restored planet's orbit is only approximately circular if the Sun's mass was changed.
6. **Float precision.** Energy drift for Verlet and RK4 cannot go below about 1e-5 with floats.
7. **Very small windows.** There is no minimum window size. A window narrower than 300 px leaves no room for the simulation view.

---

## 11. Building and running

1. Open the Xcode project (`emptyExample.xcodeproj`) in the project folder.
2. Product > Clean Build Folder (Shift+Cmd+K), then Run (Cmd+R). The app is built as `bin/FinalProject.app`.

**App name and icon.** Both are set in `Project.xcconfig`:

```
PRODUCT_NAME = FinalProject
PRODUCT_NAME[config=Debug] = FinalProject
ICON_NAME = MyApp.icns
ICON_FILE = $(ICON_NAME)
```

The icon was made from `icon.png` (1024 x 1024): `sips` resized it into `MyIcon.iconset` and `iconutil -c icns` produced `MyApp.icns`. The default openFrameworks icon lines are commented out, not deleted. If Finder still shows an old icon after a rebuild, run `killall Finder`.

**Known build problem with Google Drive.** If the build fails with `Command CodeSign failed with a nonzero exit code`, the cause is the hidden extended attributes (Finder info) that Google Drive adds to the built `.app` in `bin/`. `codesign` refuses to sign a bundle that has them. The fix is to clear them and rebuild straight away:

```
xattr -cr "<path to the project>/bin"
```

Drive can add them back after a build. The permanent fix is to build from a local copy of the whole `of_v0.12.1_osx_release` folder (outside Drive) and copy the `src/` files back to Drive as a backup.

---

## 12. Rules followed

The project follows the course constraints:

- no `std::vector`, `switch`, reference (`&`) parameters, `enum class`, templates or operator overloading of its own;
- no `ofRandom`, `ofMap` or `ofClamp` (the program has its own `mapRange`);
- `float` instead of `double`;
- all application variables are declared in `ofApp.h`;
- only core openFrameworks is used (no add-ons);
- loops are `for` loops and decisions are `if` chains.

---

## 13. Build history

The project was built in steps, checking each one before the next.

1. **Window, panel, key list.** 1000 x 640 window, the right panel and the list of keys.
2. **Math core.** The `body` and `simulation` classes, `accelerations`, `circularOrbit`, `centerOfMass`, and `stepEuler`. Tested in the console.
3. **Better integrators and conservation.** `stepVerlet`, `stepRK4`, `totalEnergy`, `angularMomentum`. Compared the three methods on Sun and Earth (section 9.1).
4. **Drawing.** `mapRange`, `toPixelX/Y`, the seven bodies, `update` with substeps, `drawBodies`.
5. **Trails and readout.** `addTrailPoint`, fading trails, `drawReadout`, the selected-body text in the panel.
6. **Interaction.** Mouse selection, all the keys, `setMass`, `removeBody`, `restoreBody`, `resetAll`, baseline restart.
7. **Extras added afterwards.** Per-body colors and radii, trails in the body color, radius that grows with mass, a movable camera (arrows and `c`), the Info block (radius, distance, speed, angular velocity), the simulation speed readout, the `s`/`d` zoom keys and the `t` soft reset, window resizing, the app name `FinalProject` and a custom icon.

The ejection check was not implemented (see section 10). The Jupiter x1000 and Jupiter removed tests, the Kepler periods and the convergence study were later run with console programs (section 9.3).

---

## 14. AI assistance disclosure

An AI assistant (Claude) was used as a tutor and reviewer. The code was written by the student. The assistance was:

- **Teaching and structure:** explaining the physics and the C++ ideas, and giving pseudocode and structure for each function (class diagrams, the three integrators, energy and angular momentum, pixel mapping, trails, readout, mouse and keys, `restoreBody`, ejection, the camera, mass-based radius, the Info block, the simulation-speed readout, window resizing, pointers versus references, and why the files are separated).
- **Code review:** reading the student's code after each step, finding compile errors and logic bugs, and testing them on separate copies (for example the missing `s->` pointer access, the Verlet move-before-kick order, the wrong initial acceleration inputs in RK4, the missing distance in the energy formula, the shadowed `simFinal` variable, the `mapRange` formula, the arrow-key math, and the `restoreBody` divide by zero for the Sun).
- **Small direct edits:** changing the `int` types to `float` in the physics and simulation files, at the student's request. Editing `Project.xcconfig` to set the app name and icon, also at the student's request.
- **App icon:** the icon image was drawn by the assistant with a Python script and converted to `MyApp.icns`.
- **Build help:** diagnosing the Xcode CodeSign error caused by Google Drive.
- **Console test programs** (`report_data/`) and the report materials file `REPORT_MATERIALS.md`, written by the assistant.
- **This documentation file**, including the derivations in section 3.6, was written by the assistant from the project code.
