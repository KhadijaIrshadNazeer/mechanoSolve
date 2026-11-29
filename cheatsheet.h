#ifndef CHEATSHEET_H
#define CHEATSHEET_H

#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ---------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------
inline int cheatReadChoice(const string &prompt, int lo, int hi)
{
    int x;
    while (true)
    {
        cout << prompt;
        if (cin >> x && x >= lo && x <= hi)
            return x;
        cout << "Invalid choice. Enter a number from " << lo << " to " << hi << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

inline void cheatPause()
{
    cout << "\nPress Enter to return to the cheatsheet menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

inline void cheatTitle(const string &t)
{
    cout << "\n+==================================================================+\n";
    cout << "  " << t << "\n";
    cout << "+==================================================================+\n";
}

inline void cheatSub(const string &t)
{
    cout << "\n--- " << t << " ---\n";
}

// ---------------------------------------------------------------
// 1. Kinematics
// ---------------------------------------------------------------
inline void cheatKinematics()
{
    cheatTitle("1. KINEMATICS (motion without forces)");

    cheatSub("Basic definitions");
    cout << "  Average speed      = total distance / total time\n";
    cout << "  Average velocity   v_avg = displacement / time = dx / dt\n";
    cout << "  Instantaneous v    v = dx/dt        (m/s)\n";
    cout << "  Acceleration       a = dv/dt        (m/s^2)\n";

    cheatSub("Equations of motion (constant acceleration)");
    cout << "  v = u + at\n";
    cout << "  s = ut + (1/2)at^2\n";
    cout << "  v^2 = u^2 + 2as\n";
    cout << "  s = ((u + v)/2) * t\n";
    cout << "  s = vt - (1/2)at^2\n";
    cout << "  where: u = initial velocity (m/s), v = final velocity (m/s)\n";
    cout << "         a = acceleration (m/s^2), t = time (s), s = displacement (m)\n";
    cout << "  Distance in nth second:  s_n = u + a(2n - 1)/2\n";

    cheatSub("Free fall (take g = 9.81 m/s^2, downward)");
    cout << "  Dropped from rest:  v = gt,  h = (1/2)gt^2,  v^2 = 2gh\n";
    cout << "  Thrown upward with speed u:\n";
    cout << "     Time to top      t = u/g\n";
    cout << "     Max height       H = u^2/(2g)\n";
    cout << "     Total flight     T = 2u/g   (return to same level)\n";

    cheatSub("Projectile motion (launch speed u at angle theta)");
    cout << "  Horizontal:  ux = u cos(theta),   x = u cos(theta) * t\n";
    cout << "  Vertical  :  uy = u sin(theta),   y = u sin(theta) * t - (1/2)gt^2\n";
    cout << "  Time of flight   T = 2u sin(theta) / g\n";
    cout << "  Maximum height   H = u^2 sin^2(theta) / (2g)\n";
    cout << "  Range            R = u^2 sin(2*theta) / g\n";
    cout << "  Max range at theta = 45 deg:  R_max = u^2 / g\n";
    cout << "  Trajectory       y = x tan(theta) - g x^2 / (2 u^2 cos^2(theta))\n";
    cout << "  Note: horizontal velocity is constant, vertical is accelerated by g.\n";

    cheatSub("Relative motion");
    cout << "  v(A relative to B) = v_A - v_B  (vector subtraction)\n";
    cout << "  Same direction: subtract speeds. Opposite direction: add speeds.\n";

    cheatPause();
}

// ---------------------------------------------------------------
// 2. Newton's laws and forces
// ---------------------------------------------------------------
inline void cheatNewton()
{
    cheatTitle("2. NEWTON'S LAWS & FORCES");

    cheatSub("Laws");
    cout << "  1st law: a body stays at rest / constant velocity unless a net\n";
    cout << "           external force acts on it (inertia).\n";
    cout << "  2nd law: F_net = ma           (N = kg*m/s^2)\n";
    cout << "           general form  F = dp/dt\n";
    cout << "  3rd law: every action has an equal and opposite reaction\n";
    cout << "           (the two forces act on DIFFERENT bodies).\n";

    cheatSub("Common forces");
    cout << "  Weight              W = mg                  (g = 9.81 m/s^2)\n";
    cout << "  Normal force        N  (perpendicular to surface)\n";
    cout << "  Static friction     f_s <= mu_s * N         (body not moving)\n";
    cout << "  Kinetic friction    f_k  = mu_k * N         (body sliding)\n";
    cout << "  Spring (Hooke)      F = kx                  (k in N/m, x in m)\n";
    cout << "  Tension             along a rope, pulling away from the body\n";
    cout << "  Drag (simple)       F_d = (1/2) rho Cd A v^2\n";

    cheatSub("Inclined plane (angle theta, mass m)");
    cout << "  Component along incline    = mg sin(theta)\n";
    cout << "  Component perp. to incline = mg cos(theta)\n";
    cout << "  Normal force               N = mg cos(theta)\n";
    cout << "  Acceleration (smooth)      a = g sin(theta)\n";
    cout << "  Acceleration (friction)    a = g (sin(theta) - mu_k cos(theta))\n";
    cout << "  Angle of repose            tan(theta) = mu_s\n";

    cheatSub("Connected bodies (Atwood machine, masses m1 > m2)");
    cout << "  a = (m1 - m2) g / (m1 + m2)\n";
    cout << "  T = 2 m1 m2 g / (m1 + m2)\n";

    cheatSub("Lift (elevator) apparent weight");
    cout << "  Accelerating up   : N = m(g + a)\n";
    cout << "  Accelerating down : N = m(g - a)\n";
    cout << "  Free fall (a = g) : N = 0 (weightless)\n";

    cheatSub("Problem steps");
    cout << "  1) Draw free-body diagram  2) Choose axes  3) Resolve forces\n";
    cout << "  4) Write sum F = ma for each axis  5) Solve  6) Check units\n";

    cheatPause();
}

// ---------------------------------------------------------------
// 3. Work, energy, power
// ---------------------------------------------------------------
inline void cheatEnergy()
{
    cheatTitle("3. WORK, ENERGY & POWER");

    cheatSub("Work");
    cout << "  W = F d cos(theta)            (J = N*m)\n";
    cout << "  W = integral of F dx          (variable force)\n";
    cout << "  Work by a spring: W = (1/2) k x^2\n";
    cout << "  Work by gravity : W = mgh (down), -mgh (up)\n";
    cout << "  theta = angle between force and displacement.\n";

    cheatSub("Energy");
    cout << "  Kinetic energy        KE = (1/2) m v^2\n";
    cout << "  Gravitational PE      PE = mgh\n";
    cout << "  Elastic PE (spring)   PE = (1/2) k x^2\n";
    cout << "  Work-Energy theorem   W_net = delta KE = (1/2)m v^2 - (1/2)m u^2\n";
    cout << "  KE in terms of p      KE = p^2 / (2m)\n";

    cheatSub("Conservation of mechanical energy");
    cout << "  KE_1 + PE_1 = KE_2 + PE_2       (no friction / non-conservative forces)\n";
    cout << "  With friction: KE_1 + PE_1 = KE_2 + PE_2 + W_friction\n";

    cheatSub("Power and efficiency");
    cout << "  Average power   P = W / t          (W = J/s)\n";
    cout << "  Instantaneous   P = F v cos(theta)\n";
    cout << "  Efficiency      eta = (useful output / input) * 100 %\n";
    cout << "  1 hp = 745.7 W,  1 kWh = 3.6 x 10^6 J\n";

    cheatPause();
}

// ---------------------------------------------------------------
// 4. Momentum & collisions
// ---------------------------------------------------------------
inline void cheatMomentum()
{
    cheatTitle("4. MOMENTUM, IMPULSE & COLLISIONS");

    cheatSub("Definitions");
    cout << "  Linear momentum   p = mv                 (kg*m/s)\n";
    cout << "  Impulse           J = F * dt = delta p   (N*s)\n";
    cout << "  Impulse = area under the F-t graph\n";

    cheatSub("Conservation of momentum (no external force)");
    cout << "  m1 u1 + m2 u2 = m1 v1 + m2 v2\n";

    cheatSub("Collision types");
    cout << "  Elastic          : momentum and KE both conserved, e = 1\n";
    cout << "  Inelastic        : momentum conserved, KE lost, 0 < e < 1\n";
    cout << "  Perfectly inelastic: bodies stick together, e = 0\n";
    cout << "                     v = (m1 u1 + m2 u2) / (m1 + m2)\n";
    cout << "  Coefficient of restitution  e = (v2 - v1) / (u1 - u2)\n";

    cheatSub("1-D elastic collision results");
    cout << "  v1 = ((m1 - m2) u1 + 2 m2 u2) / (m1 + m2)\n";
    cout << "  v2 = ((m2 - m1) u2 + 2 m1 u1) / (m1 + m2)\n";
    cout << "  Equal masses swap velocities.\n";

    cheatSub("Others");
    cout << "  Centre of mass  x_cm = (m1 x1 + m2 x2 + ...) / (m1 + m2 + ...)\n";
    cout << "  Rocket (thrust) F = v_exhaust * (dm/dt)\n";
    cout << "  Ball bouncing   h_n = e^(2n) * h_0\n";

    cheatPause();
}

// ---------------------------------------------------------------
// 5. Circular & rotational motion
// ---------------------------------------------------------------
inline void cheatRotation()
{
    cheatTitle("5. CIRCULAR & ROTATIONAL MOTION");

    cheatSub("Circular motion");
    cout << "  Angular displacement   theta  (rad)     360 deg = 2*pi rad\n";
    cout << "  Angular velocity       omega = dtheta/dt = 2*pi*f = 2*pi/T   (rad/s)\n";
    cout << "  Linear speed           v = r * omega\n";
    cout << "  Centripetal accel.     a_c = v^2 / r = r * omega^2\n";
    cout << "  Centripetal force      F_c = m v^2 / r = m r omega^2\n";
    cout << "  Tangential accel.      a_t = r * alpha\n";
    cout << "  Frequency f = 1/T (Hz),  rpm to rad/s: omega = rpm * 2*pi / 60\n";

    cheatSub("Rotational kinematics (constant alpha)");
    cout << "  omega = omega_0 + alpha t\n";
    cout << "  theta = omega_0 t + (1/2) alpha t^2\n";
    cout << "  omega^2 = omega_0^2 + 2 alpha theta\n";

    cheatSub("Rotational dynamics");
    cout << "  Torque             tau = r F sin(theta) = I alpha     (N*m)\n";
    cout << "  Angular momentum   L = I omega  =  r p sin(theta)\n";
    cout << "  Rotational KE      KE = (1/2) I omega^2\n";
    cout << "  Rolling KE         KE = (1/2) m v^2 + (1/2) I omega^2\n";
    cout << "  Conservation       L = constant if net torque = 0\n";
    cout << "  Power              P = tau * omega\n";

    cheatSub("Moments of inertia (I)");
    cout << "  Point mass at r              I = m r^2\n";
    cout << "  Thin ring / hoop (axis centre)  I = M R^2\n";
    cout << "  Solid disc / cylinder        I = (1/2) M R^2\n";
    cout << "  Solid sphere                 I = (2/5) M R^2\n";
    cout << "  Hollow sphere                I = (2/3) M R^2\n";
    cout << "  Thin rod, centre             I = (1/12) M L^2\n";
    cout << "  Thin rod, end                I = (1/3) M L^2\n";
    cout << "  Parallel axis theorem        I = I_cm + M d^2\n";
    cout << "  Perpendicular axis (planar)  I_z = I_x + I_y\n";

    cheatSub("Banking of roads");
    cout << "  Banked, no friction:  tan(theta) = v^2 / (r g)\n";
    cout << "  Flat road (max speed): v_max = sqrt(mu * r * g)\n";

    cheatPause();
}

// ---------------------------------------------------------------
// 13. Constants & prefixes
// ---------------------------------------------------------------
inline void cheatConstants()
{
    cheatTitle("6. CONSTANTS, PREFIXES & CONVERSIONS");

    cheatSub("Physical constants");
    cout << "  g (standard gravity)      9.80665 m/s^2\n";
    cout << "  G (gravitation)           6.674e-11 N*m^2/kg^2\n";
    cout << "  c (speed of light)        2.998e8 m/s\n";
    cout << "  Speed of sound (20 C)     343 m/s\n";
    cout << "  R (gas constant)          8.314 J/(mol*K)\n";
    cout << "  k_B (Boltzmann)           1.381e-23 J/K\n";
    cout << "  N_A (Avogadro)            6.022e23 /mol\n";
    cout << "  sigma (Stefan-Boltzmann)  5.670e-8 W/(m^2*K^4)\n";
    cout << "  h (Planck)                6.626e-34 J*s\n";
    cout << "  e (elementary charge)     1.602e-19 C\n";
    cout << "  Atmospheric pressure      101325 Pa\n";
    cout << "  pi = 3.14159265,  e = 2.71828183\n";

    cheatSub("SI prefixes");
    cout << "  giga  G = 10^9      mega  M = 10^6      kilo  k = 10^3\n";
    cout << "  centi c = 10^-2     milli m = 10^-3     micro u = 10^-6\n";
    cout << "  nano  n = 10^-9     pico  p = 10^-12\n";

    cheatSub("Derived SI units");
    cout << "  Force     N   = kg*m/s^2          Pressure  Pa = N/m^2\n";
    cout << "  Energy    J   = N*m               Power     W  = J/s\n";
    cout << "  Frequency Hz  = 1/s               Torque    N*m\n";

    cheatSub("Handy conversions");
    cout << "  1 inch = 25.4 mm       1 ft = 0.3048 m       1 mile = 1.609 km\n";
    cout << "  1 lb = 0.4536 kg       1 lbf = 4.448 N       1 kgf = 9.807 N\n";
    cout << "  1 psi = 6895 Pa        1 bar = 10^5 Pa       1 hp = 745.7 W\n";
    cout << "  1 cal = 4.184 J        1 BTU = 1055 J        1 kWh = 3.6 MJ\n";
    cout << "  1 km/h = 0.2778 m/s    1 mph = 0.4470 m/s    1 knot = 0.5144 m/s\n";
    cout << "  (Use option 3 in the main menu for the full unit converter.)\n";

    cheatPause();
}

// ---------------------------------------------------------------
// Main entry point (call this from main)
// ---------------------------------------------------------------
inline void cheatsheet()
{
    while (true)
    {
        cout << "\n========= MECHANICS CHEATSHEET =========\n";
        cout << " 1. Kinematics (SUVAT, projectile)\n";
        cout << " 2. Newton's laws & forces\n";
        cout << " 3. Work, energy & power\n";
        cout << " 4. Momentum, impulse & collisions\n";
        cout << " 5. Circular & rotational motion\n";
        cout << " 6. Constants, prefixes & conversions\n";
        cout << " 0. Back to main menu\n";

        int ch = cheatReadChoice("Select topic: ", 0, 6);

        switch (ch)
        {
            case 0:  return;
            case 1:  cheatKinematics(); break;
            case 2:  cheatNewton();     break;
            case 3:  cheatEnergy();     break;
            case 4:  cheatMomentum();   break;
            case 5:  cheatRotation();   break;
            case 6:  cheatConstants();  break;
        }
    }
}

#endif