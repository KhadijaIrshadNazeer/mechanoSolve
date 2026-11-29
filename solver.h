#ifndef SOLVER_H
#define SOLVER_H

#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <limits>
#include <iomanip>
using namespace std;

const double SOLV_G  = 9.81;
const double SOLV_PI = 3.14159265358979323846;

// ---------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------
inline string sv(double x)                       // number -> clean string
{
    if (fabs(x) < 1e-12) x = 0;
    ostringstream o;
    o << setprecision(6) << x;
    return o.str();
}

inline int solvReadChoice(const string &prompt, int lo, int hi)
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

inline double solvRead(const string &prompt)     // any number
{
    double v;
    while (true)
    {
        cout << prompt;
        if (cin >> v)
            return v;
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

inline double solvReadPos(const string &prompt)  // > 0
{
    while (true)
    {
        double v = solvRead(prompt);
        if (v > 0) return v;
        cout << "Value must be greater than zero.\n";
    }
}

inline double solvReadNN(const string &prompt)   // >= 0
{
    while (true)
    {
        double v = solvRead(prompt);
        if (v >= 0) return v;
        cout << "Value must be zero or positive.\n";
    }
}

inline double solvReadRange(const string &prompt, double lo, double hi)
{
    while (true)
    {
        double v = solvRead(prompt);
        if (v >= lo && v <= hi) return v;
        cout << "Value must be between " << lo << " and " << hi << ".\n";
    }
}

inline void solvPause()
{
    cout << "\nPress Enter to return to the solver menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

inline void solvTitle(const string &t)
{
    cout << "\n+==================================================================+\n";
    cout << "  " << t << "\n";
    cout << "+==================================================================+\n";
}

inline void solvHead(const string &t)
{
    cout << "\n=== " << t << " ===\n";
}

// ---------------------------------------------------------------
// 1. Kinematics (SUVAT)
// ---------------------------------------------------------------
inline void solveKinematics()
{
    solvTitle("KINEMATICS (constant acceleration)");
    cout << "Equations: v = u + at,  s = ut + 1/2 a t^2,  v^2 = u^2 + 2as,  s = (u+v)t/2\n";
    cout << "Enter exactly THREE known quantities. Sign matters (+ / - direction).\n\n";

    const char *nm[5] = {"u (initial velocity, m/s)", "v (final velocity, m/s)",
                         "a (acceleration, m/s^2)", "s (displacement, m)", "t (time, s)"};
    bool k[5] = {false, false, false, false, false};
    double val[5] = {0, 0, 0, 0, 0};
    int cnt = 0;

    for (int i = 0; i < 5; i++)
    {
        if (cnt == 3) { k[i] = false; continue; }
        int yes = solvReadChoice("Is " + string(nm[i]) + " known? (1=yes, 0=no): ", 0, 1);
        if (yes == 1)
        {
            k[i] = true;
            val[i] = solvRead("   Enter value: ");
            cnt++;
        }
    }

    if (cnt != 3)
    {
        cout << "\nError: you must give exactly three known quantities.\n";
        solvPause();
        return;
    }
    if (k[4] && val[4] < 0)
    {
        cout << "\nError: time cannot be negative.\n";
        solvPause();
        return;
    }

    double u = val[0], v = val[1], a = val[2], s = val[3], t = val[4];
    bool ku = k[0], kv = k[1], ka = k[2], ks = k[3], kt = k[4];

    solvHead("GIVEN");
    if (ku) cout << "  u = " << sv(u) << " m/s\n";
    if (kv) cout << "  v = " << sv(v) << " m/s\n";
    if (ka) cout << "  a = " << sv(a) << " m/s^2\n";
    if (ks) cout << "  s = " << sv(s) << " m\n";
    if (kt) cout << "  t = " << sv(t) << " s\n";

    solvHead("FIND");
    cout << " ";
    if (!ku) cout << " u";
    if (!kv) cout << " v";
    if (!ka) cout << " a";
    if (!ks) cout << " s";
    if (!kt) cout << " t";
    cout << "\n";

    solvHead("SOLUTION");
    bool done = false;

    // --- unknown v, s ---
    if (!kv && !ks)
    {
        cout << "Step 1: v = u + at\n";
        v = u + a * t;
        cout << "        v = " << sv(u) << " + (" << sv(a) << ")(" << sv(t) << ") = " << sv(v) << " m/s\n";
        cout << "Step 2: s = ut + 1/2 a t^2\n";
        s = u * t + 0.5 * a * t * t;
        cout << "        s = (" << sv(u) << ")(" << sv(t) << ") + 0.5(" << sv(a) << ")(" << sv(t) << ")^2 = "
             << sv(s) << " m\n";
        done = true;
    }
    // --- unknown u, s ---
    else if (!ku && !ks)
    {
        cout << "Step 1: u = v - at\n";
        u = v - a * t;
        cout << "        u = " << sv(v) << " - (" << sv(a) << ")(" << sv(t) << ") = " << sv(u) << " m/s\n";
        cout << "Step 2: s = vt - 1/2 a t^2\n";
        s = v * t - 0.5 * a * t * t;
        cout << "        s = (" << sv(v) << ")(" << sv(t) << ") - 0.5(" << sv(a) << ")(" << sv(t) << ")^2 = "
             << sv(s) << " m\n";
        done = true;
    }
    // --- unknown a, s ---
    else if (!ka && !ks)
    {
        if (t == 0) { cout << "Error: t = 0 gives no solution for a.\n"; solvPause(); return; }
        cout << "Step 1: a = (v - u) / t\n";
        a = (v - u) / t;
        cout << "        a = (" << sv(v) << " - " << sv(u) << ") / " << sv(t) << " = " << sv(a) << " m/s^2\n";
        cout << "Step 2: s = (u + v)t / 2\n";
        s = (u + v) * t / 2.0;
        cout << "        s = (" << sv(u) << " + " << sv(v) << ")(" << sv(t) << ") / 2 = " << sv(s) << " m\n";
        done = true;
    }
    // --- unknown u, v ---
    else if (!ku && !kv)
    {
        if (t == 0) { cout << "Error: t = 0 gives no solution for u.\n"; solvPause(); return; }
        cout << "Step 1: from s = ut + 1/2 a t^2  ->  u = (s - 1/2 a t^2) / t\n";
        u = (s - 0.5 * a * t * t) / t;
        cout << "        u = (" << sv(s) << " - 0.5(" << sv(a) << ")(" << sv(t) << ")^2) / " << sv(t)
             << " = " << sv(u) << " m/s\n";
        cout << "Step 2: v = u + at\n";
        v = u + a * t;
        cout << "        v = " << sv(u) << " + (" << sv(a) << ")(" << sv(t) << ") = " << sv(v) << " m/s\n";
        done = true;
    }
    // --- unknown u, a ---
    else if (!ku && !ka)
    {
        if (t == 0) { cout << "Error: t = 0 gives no solution.\n"; solvPause(); return; }
        cout << "Step 1: from s = (u + v)t/2  ->  u = 2s/t - v\n";
        u = 2.0 * s / t - v;
        cout << "        u = 2(" << sv(s) << ")/" << sv(t) << " - (" << sv(v) << ") = " << sv(u) << " m/s\n";
        cout << "Step 2: a = (v - u) / t\n";
        a = (v - u) / t;
        cout << "        a = (" << sv(v) << " - " << sv(u) << ") / " << sv(t) << " = " << sv(a) << " m/s^2\n";
        done = true;
    }
    // --- unknown v, a ---
    else if (!kv && !ka)
    {
        if (t == 0) { cout << "Error: t = 0 gives no solution.\n"; solvPause(); return; }
        cout << "Step 1: from s = (u + v)t/2  ->  v = 2s/t - u\n";
        v = 2.0 * s / t - u;
        cout << "        v = 2(" << sv(s) << ")/" << sv(t) << " - (" << sv(u) << ") = " << sv(v) << " m/s\n";
        cout << "Step 2: a = (v - u) / t\n";
        a = (v - u) / t;
        cout << "        a = (" << sv(v) << " - " << sv(u) << ") / " << sv(t) << " = " << sv(a) << " m/s^2\n";
        done = true;
    }
    // --- unknown a, t ---
    else if (!ka && !kt)
    {
        if (s == 0 || (u + v) == 0)
        {
            cout << "Error: this combination is undefined (s = 0 or u + v = 0).\n";
            solvPause();
            return;
        }
        cout << "Step 1: v^2 = u^2 + 2as  ->  a = (v^2 - u^2) / (2s)\n";
        a = (v * v - u * u) / (2.0 * s);
        cout << "        a = ((" << sv(v) << ")^2 - (" << sv(u) << ")^2) / (2 x " << sv(s) << ") = "
             << sv(a) << " m/s^2\n";
        cout << "Step 2: s = (u + v)t / 2  ->  t = 2s / (u + v)\n";
        t = 2.0 * s / (u + v);
        cout << "        t = 2(" << sv(s) << ") / (" << sv(u) << " + " << sv(v) << ") = " << sv(t) << " s\n";
        if (t < 0) cout << "  WARNING: t is negative, so these values are not physically consistent.\n";
        done = true;
    }
    // --- unknown s, t ---
    else if (!ks && !kt)
    {
        if (a == 0)
        {
            cout << "Error: a = 0 gives no unique solution for s and t.\n";
            solvPause();
            return;
        }
        cout << "Step 1: v^2 = u^2 + 2as  ->  s = (v^2 - u^2) / (2a)\n";
        s = (v * v - u * u) / (2.0 * a);
        cout << "        s = ((" << sv(v) << ")^2 - (" << sv(u) << ")^2) / (2 x " << sv(a) << ") = "
             << sv(s) << " m\n";
        cout << "Step 2: v = u + at  ->  t = (v - u) / a\n";
        t = (v - u) / a;
        cout << "        t = (" << sv(v) << " - " << sv(u) << ") / " << sv(a) << " = " << sv(t) << " s\n";
        if (t < 0) cout << "  WARNING: t is negative, so these values are not physically consistent.\n";
        done = true;
    }
    // --- unknown u, t (two possible answers) ---
    else if (!ku && !kt)
    {
        cout << "Step 1: v^2 = u^2 + 2as  ->  u = +/- sqrt(v^2 - 2as)\n";
        if (a == 0)
        {
            if (v == 0) { cout << "Error: undefined for a = 0 and v = 0.\n"; solvPause(); return; }
            u = v;
            t = s / v;
            cout << "        a = 0, so u = v = " << sv(u) << " m/s and t = s/v = " << sv(t) << " s\n";
            done = true;
        }
        else
        {
            double disc = v * v - 2.0 * a * s;
            cout << "        v^2 - 2as = (" << sv(v) << ")^2 - 2(" << sv(a) << ")(" << sv(s) << ") = "
                 << sv(disc) << "\n";
            if (disc < 0) { cout << "Error: negative under square root, no real solution.\n"; solvPause(); return; }
            double r = sqrt(disc);
            cout << "Step 2: t = (v - u) / a for each value of u:\n";
            for (int i = 0; i < 2; i++)
            {
                double uu = (i == 0) ? r : -r;
                double tt = (v - uu) / a;
                cout << "        u = " << sv(uu) << " m/s  ->  t = " << sv(tt) << " s";
                cout << (tt < 0 ? "   (rejected: negative time)" : "   (valid)") << "\n";
                if (r == 0) break;
            }
            cout << "\nANSWER: see the valid line(s) above.\n";
        }
        if (!done) { solvPause(); return; }
    }
    // --- unknown v, t (two possible answers) ---
    else if (!kv && !kt)
    {
        cout << "Step 1: v^2 = u^2 + 2as  ->  v = +/- sqrt(u^2 + 2as)\n";
        if (a == 0)
        {
            if (u == 0) { cout << "Error: undefined for a = 0 and u = 0.\n"; solvPause(); return; }
            v = u;
            t = s / u;
            cout << "        a = 0, so v = u = " << sv(v) << " m/s and t = s/u = " << sv(t) << " s\n";
            done = true;
        }
        else
        {
            double disc = u * u + 2.0 * a * s;
            cout << "        u^2 + 2as = (" << sv(u) << ")^2 + 2(" << sv(a) << ")(" << sv(s) << ") = "
                 << sv(disc) << "\n";
            if (disc < 0) { cout << "Error: negative under square root, no real solution.\n"; solvPause(); return; }
            double r = sqrt(disc);
            cout << "Step 2: t = (v - u) / a for each value of v:\n";
            for (int i = 0; i < 2; i++)
            {
                double vv = (i == 0) ? r : -r;
                double tt = (vv - u) / a;
                cout << "        v = " << sv(vv) << " m/s  ->  t = " << sv(tt) << " s";
                cout << (tt < 0 ? "   (rejected: negative time)" : "   (valid)") << "\n";
                if (r == 0) break;
            }
            cout << "\nANSWER: see the valid line(s) above.\n";
        }
        if (!done) { solvPause(); return; }
    }

    if (done)
    {
        solvHead("ANSWER");
        if (!ku) cout << "  u = " << sv(u) << " m/s\n";
        if (!kv) cout << "  v = " << sv(v) << " m/s\n";
        if (!ka) cout << "  a = " << sv(a) << " m/s^2\n";
        if (!ks) cout << "  s = " << sv(s) << " m\n";
        if (!kt) cout << "  t = " << sv(t) << " s\n";
        cout << "\nCheck: v^2 = " << sv(v * v) << "   and   u^2 + 2as = " << sv(u * u + 2 * a * s) << "\n";
    }
    solvPause();
}

// ---------------------------------------------------------------
// 2. Projectile motion
// ---------------------------------------------------------------
inline void solveProjectile()
{
    solvTitle("PROJECTILE MOTION");
    double u  = solvReadPos("Launch speed u (m/s): ");
    double th = solvReadRange("Launch angle (degrees, -90 to 90, above horizontal is +): ", -90, 90);
    double h0 = solvReadNN("Launch height above ground (m, 0 if on ground): ");

    double rad = th * SOLV_PI / 180.0;
    double ux = u * cos(rad), uy = u * sin(rad);

    solvHead("GIVEN");
    cout << "  u = " << sv(u) << " m/s,  angle = " << sv(th) << " deg,  h0 = " << sv(h0)
         << " m,  g = " << SOLV_G << " m/s^2\n";

    solvHead("SOLUTION");
    cout << "Step 1: Split the velocity into components\n";
    cout << "        ux = u cos(theta) = " << sv(u) << " x cos(" << sv(th) << ") = " << sv(ux) << " m/s\n";
    cout << "        uy = u sin(theta) = " << sv(u) << " x sin(" << sv(th) << ") = " << sv(uy) << " m/s\n";

    cout << "Step 2: Time of flight (solve h0 + uy t - 1/2 g t^2 = 0 for t > 0)\n";
    cout << "        t = (uy + sqrt(uy^2 + 2 g h0)) / g\n";
    double T = (uy + sqrt(uy * uy + 2.0 * SOLV_G * h0)) / SOLV_G;
    cout << "        t = (" << sv(uy) << " + sqrt((" << sv(uy) << ")^2 + 2(" << SOLV_G << ")(" << sv(h0)
         << "))) / " << SOLV_G << " = " << sv(T) << " s\n";

    cout << "Step 3: Maximum height\n";
    double H = h0;
    if (uy > 0)
    {
        H = h0 + uy * uy / (2.0 * SOLV_G);
        double tp = uy / SOLV_G;
        cout << "        Time to top = uy / g = " << sv(tp) << " s\n";
        cout << "        H = h0 + uy^2 / (2g) = " << sv(h0) << " + (" << sv(uy) << ")^2 / (2 x " << SOLV_G
             << ") = " << sv(H) << " m\n";
    }
    else
    {
        cout << "        Launched level or downward, so the highest point is the launch point: H = "
             << sv(H) << " m\n";
    }

    cout << "Step 4: Horizontal range (horizontal speed is constant)\n";
    double R = ux * T;
    cout << "        R = ux x t = " << sv(ux) << " x " << sv(T) << " = " << sv(R) << " m\n";

    cout << "Step 5: Velocity just before landing\n";
    double vy = uy - SOLV_G * T;
    double vf = sqrt(ux * ux + vy * vy);
    double ang = atan2(-vy, ux) * 180.0 / SOLV_PI;
    cout << "        vx = " << sv(ux) << " m/s,   vy = uy - g t = " << sv(uy) << " - " << SOLV_G << " x "
         << sv(T) << " = " << sv(vy) << " m/s\n";
    cout << "        speed = sqrt(vx^2 + vy^2) = " << sv(vf) << " m/s\n";
    cout << "        angle below horizontal = atan(|vy| / vx) = " << sv(ang) << " deg\n";

    solvHead("ANSWER");
    cout << "  Time of flight   = " << sv(T) << " s\n";
    cout << "  Maximum height   = " << sv(H) << " m (above ground)\n";
    cout << "  Range            = " << sv(R) << " m\n";
    cout << "  Impact speed     = " << sv(vf) << " m/s at " << sv(ang) << " deg below horizontal\n";
    solvPause();
}

// ---------------------------------------------------------------
// 3. Forces: horizontal surface and inclined plane
// ---------------------------------------------------------------
inline void solveForces()
{
    solvTitle("NEWTON'S LAWS & FRICTION");
    cout << "1. Block on a horizontal surface (pulled by a force)\n";
    cout << "2. Block on an inclined plane\n";
    int c = solvReadChoice("Select: ", 1, 2);

    if (c == 1)
    {
        double m  = solvReadPos("Mass m (kg): ");
        double F  = solvReadNN("Applied force F (N): ");
        double th = solvReadRange("Angle of force above horizontal (deg, 0 to 90): ", 0, 90);
        double ms = solvReadNN("Coefficient of static friction mu_s: ");
        double mk = solvReadNN("Coefficient of kinetic friction mu_k: ");

        double rad = th * SOLV_PI / 180.0;
        double Fx = F * cos(rad), Fy = F * sin(rad);

        solvHead("GIVEN");
        cout << "  m = " << sv(m) << " kg, F = " << sv(F) << " N at " << sv(th) << " deg, mu_s = "
             << sv(ms) << ", mu_k = " << sv(mk) << ", g = " << SOLV_G << "\n";

        solvHead("SOLUTION");
        cout << "Step 1: Resolve the applied force\n";
        cout << "        Fx = F cos(theta) = " << sv(Fx) << " N\n";
        cout << "        Fy = F sin(theta) = " << sv(Fy) << " N\n";

        cout << "Step 2: Vertical equilibrium for the normal force\n";
        cout << "        N + Fy = mg   ->   N = mg - Fy = " << sv(m) << " x " << SOLV_G << " - " << sv(Fy) << "\n";
        double N = m * SOLV_G - Fy;
        cout << "        N = " << sv(N) << " N\n";
        if (N <= 0)
        {
            cout << "\nThe upward component of F is at least the weight, so the block lifts off the surface.\n";
            cout << "Friction is zero and vertical motion needs a different analysis.\n";
            solvPause();
            return;
        }

        cout << "Step 3: Does the block start to move?\n";
        double fmax = ms * N;
        cout << "        Maximum static friction = mu_s N = " << sv(ms) << " x " << sv(N) << " = " << sv(fmax) << " N\n";
        cout << "        Compare with Fx = " << sv(Fx) << " N\n";

        solvHead("ANSWER");
        if (Fx <= fmax)
        {
            cout << "  Fx <= max static friction, so the block does NOT move.\n";
            cout << "  Friction force = " << sv(Fx) << " N (equals Fx)\n";
            cout << "  Acceleration   = 0 m/s^2\n";
        }
        else
        {
            double fk = mk * N;
            cout << "Step 4: Block slides. Kinetic friction f_k = mu_k N = " << sv(mk) << " x " << sv(N)
                 << " = " << sv(fk) << " N\n";
            double a = (Fx - fk) / m;
            cout << "Step 5: Newton's 2nd law  F_net = ma  ->  a = (Fx - f_k) / m = (" << sv(Fx) << " - "
                 << sv(fk) << ") / " << sv(m) << "\n\n";
            cout << "  Block slides.\n";
            cout << "  Normal force   = " << sv(N) << " N\n";
            cout << "  Friction force = " << sv(fk) << " N\n";
            cout << "  Acceleration   = " << sv(a) << " m/s^2\n";
        }
    }
    else
    {
        double m  = solvReadPos("Mass m (kg): ");
        double th = solvReadRange("Incline angle (degrees, greater than 0 and less than 90): ", 0.0001, 89.9999);
        double ms = solvReadNN("Coefficient of static friction mu_s: ");
        double mk = solvReadNN("Coefficient of kinetic friction mu_k: ");
        double L  = solvReadNN("Length to slide along the incline (m, 0 to skip): ");

        double rad = th * SOLV_PI / 180.0;
        double Wpar = m * SOLV_G * sin(rad);
        double N = m * SOLV_G * cos(rad);

        solvHead("GIVEN");
        cout << "  m = " << sv(m) << " kg, theta = " << sv(th) << " deg, mu_s = " << sv(ms)
             << ", mu_k = " << sv(mk) << ", g = " << SOLV_G << "\n";

        solvHead("SOLUTION");
        cout << "Step 1: Weight components\n";
        cout << "        Along incline    mg sin(theta) = " << sv(m) << " x " << SOLV_G << " x sin(" << sv(th)
             << ") = " << sv(Wpar) << " N\n";
        cout << "        Perp. to incline mg cos(theta) = " << sv(N) << " N\n";
        cout << "Step 2: Normal force  N = mg cos(theta) = " << sv(N) << " N\n";
        double fmax = ms * N;
        cout << "Step 3: Maximum static friction = mu_s N = " << sv(fmax) << " N\n";
        cout << "        Compare with mg sin(theta) = " << sv(Wpar) << " N\n";

        solvHead("ANSWER");
        if (Wpar <= fmax)
        {
            cout << "  mg sin(theta) <= max static friction, so the block stays AT REST.\n";
            cout << "  Friction force = " << sv(Wpar) << " N (up the incline)\n";
            cout << "  Acceleration   = 0 m/s^2\n";
            cout << "  (Equivalent check: tan(theta) = " << sv(tan(rad)) << " <= mu_s = " << sv(ms) << ")\n";
        }
        else
        {
            double fk = mk * N;
            double a = (Wpar - fk) / m;
            cout << "Step 4: Block slides down. Kinetic friction f_k = mu_k N = " << sv(fk) << " N\n";
            cout << "Step 5: Newton's 2nd law along incline: mg sin(theta) - f_k = ma\n";
            cout << "        a = g (sin(theta) - mu_k cos(theta)) = " << sv(a) << " m/s^2\n\n";
            cout << "  The block slides down the incline.\n";
            cout << "  Normal force   = " << sv(N) << " N\n";
            cout << "  Friction force = " << sv(fk) << " N\n";
            cout << "  Acceleration   = " << sv(a) << " m/s^2\n";
            if (L > 0 && a > 0)
            {
                double v = sqrt(2.0 * a * L);
                double t = v / a;
                cout << "Step 6: Starting from rest, over L = " << sv(L) << " m:\n";
                cout << "        v = sqrt(2aL) = " << sv(v) << " m/s,   t = v/a = " << sv(t) << " s\n";
                cout << "  Speed at bottom = " << sv(v) << " m/s, time taken = " << sv(t) << " s\n";
            }
        }
    }
    solvPause();
}

// ---------------------------------------------------------------
// 4. Work, energy and power
// ---------------------------------------------------------------
inline void solveEnergy()
{
    solvTitle("WORK, ENERGY & POWER");
    cout << "1. Work done by a force (and power)\n";
    cout << "2. Energy conservation: find final speed (with optional energy loss)\n";
    cout << "3. Spring launch: speed of a mass released from a compressed spring\n";
    int c = solvReadChoice("Select: ", 1, 3);

    if (c == 1)
    {
        double F  = solvReadNN("Force F (N): ");
        double d  = solvReadNN("Displacement d (m): ");
        double th = solvReadRange("Angle between force and displacement (deg, 0 to 180): ", 0, 180);
        double t  = solvReadNN("Time taken (s, 0 to skip power): ");

        solvHead("SOLUTION");
        cout << "Step 1: W = F d cos(theta)\n";
        double W = F * d * cos(th * SOLV_PI / 180.0);
        cout << "        W = " << sv(F) << " x " << sv(d) << " x cos(" << sv(th) << ") = " << sv(W) << " J\n";
        solvHead("ANSWER");
        cout << "  Work done = " << sv(W) << " J\n";
        if (t > 0)
        {
            cout << "Step 2: P = W / t = " << sv(W) << " / " << sv(t) << "\n";
            cout << "  Average power = " << sv(W / t) << " W  (" << sv(W / t / 745.7) << " hp)\n";
        }
    }
    else if (c == 2)
    {
        double m  = solvReadPos("Mass m (kg): ");
        double h1 = solvRead("Initial height h1 (m): ");
        double v1 = solvReadNN("Initial speed v1 (m/s): ");
        double h2 = solvRead("Final height h2 (m): ");
        double Wf = solvReadNN("Energy lost to friction/drag (J, 0 if none): ");

        solvHead("SOLUTION");
        cout << "Step 1: Initial energy  E1 = mgh1 + 1/2 m v1^2\n";
        double PE1 = m * SOLV_G * h1, KE1 = 0.5 * m * v1 * v1;
        cout << "        PE1 = " << sv(m) << " x " << SOLV_G << " x " << sv(h1) << " = " << sv(PE1) << " J\n";
        cout << "        KE1 = 0.5 x " << sv(m) << " x (" << sv(v1) << ")^2 = " << sv(KE1) << " J\n";
        double E1 = PE1 + KE1;
        cout << "        E1  = " << sv(E1) << " J\n";
        cout << "Step 2: Energy balance  E1 = PE2 + KE2 + W_loss\n";
        double PE2 = m * SOLV_G * h2;
        cout << "        PE2 = " << sv(PE2) << " J,   W_loss = " << sv(Wf) << " J\n";
        double KE2 = E1 - PE2 - Wf;
        cout << "        KE2 = E1 - PE2 - W_loss = " << sv(KE2) << " J\n";
        solvHead("ANSWER");
        if (KE2 < 0)
        {
            cout << "  KE2 is negative, so the object does NOT have enough energy to reach that height.\n";
        }
        else
        {
            double v2 = sqrt(2.0 * KE2 / m);
            cout << "Step 3: KE2 = 1/2 m v2^2  ->  v2 = sqrt(2 KE2 / m) = sqrt(2 x " << sv(KE2) << " / "
                 << sv(m) << ")\n";
            cout << "  Final speed = " << sv(v2) << " m/s\n";
        }
    }
    else
    {
        double m = solvReadPos("Mass m (kg): ");
        double k = solvReadPos("Spring constant k (N/m): ");
        double x = solvReadPos("Compression x (m): ");

        solvHead("SOLUTION");
        cout << "Step 1: Stored elastic energy  E = 1/2 k x^2\n";
        double E = 0.5 * k * x * x;
        cout << "        E = 0.5 x " << sv(k) << " x (" << sv(x) << ")^2 = " << sv(E) << " J\n";
        cout << "Step 2: All energy becomes kinetic (no friction):  1/2 m v^2 = E\n";
        double v = sqrt(2.0 * E / m);
        cout << "        v = sqrt(2E / m) = sqrt(2 x " << sv(E) << " / " << sv(m) << ")\n";
        solvHead("ANSWER");
        cout << "  Stored energy = " << sv(E) << " J\n";
        cout << "  Release speed = " << sv(v) << " m/s\n";
    }
    solvPause();
}

// ---------------------------------------------------------------
// 5. Momentum & collisions
// ---------------------------------------------------------------
inline void solveCollision()
{
    solvTitle("MOMENTUM & COLLISIONS (1-D)");
    cout << "Right is positive. e = 1 elastic, e = 0 perfectly inelastic (stick together).\n\n";
    double m1 = solvReadPos("Mass m1 (kg): ");
    double u1 = solvRead("Initial velocity u1 (m/s): ");
    double m2 = solvReadPos("Mass m2 (kg): ");
    double u2 = solvRead("Initial velocity u2 (m/s): ");
    double e  = solvReadRange("Coefficient of restitution e (0 to 1): ", 0, 1);

    solvHead("GIVEN");
    cout << "  m1 = " << sv(m1) << " kg, u1 = " << sv(u1) << " m/s\n";
    cout << "  m2 = " << sv(m2) << " kg, u2 = " << sv(u2) << " m/s,   e = " << sv(e) << "\n";
    if (u1 <= u2)
        cout << "  NOTE: u1 <= u2, so body 1 (on the left) will not catch body 2. Results assume they interact anyway.\n";

    solvHead("SOLUTION");
    cout << "Step 1: Total momentum before  p = m1 u1 + m2 u2\n";
    double p = m1 * u1 + m2 * u2;
    cout << "        p = " << sv(m1) << "(" << sv(u1) << ") + " << sv(m2) << "(" << sv(u2) << ") = "
         << sv(p) << " kg*m/s\n";
    cout << "Step 2: Momentum conservation:  m1 v1 + m2 v2 = p\n";
    cout << "Step 3: Restitution:  v2 - v1 = e (u1 - u2) = " << sv(e * (u1 - u2)) << "\n";
    cout << "Step 4: Solve the two equations\n";
    double v1 = (p - m2 * e * (u1 - u2)) / (m1 + m2);
    double v2 = (p + m1 * e * (u1 - u2)) / (m1 + m2);
    cout << "        v1 = (p - m2 e (u1 - u2)) / (m1 + m2) = " << sv(v1) << " m/s\n";
    cout << "        v2 = (p + m1 e (u1 - u2)) / (m1 + m2) = " << sv(v2) << " m/s\n";

    double KEb = 0.5 * m1 * u1 * u1 + 0.5 * m2 * u2 * u2;
    double KEa = 0.5 * m1 * v1 * v1 + 0.5 * m2 * v2 * v2;
    cout << "Step 5: Energy check\n";
    cout << "        KE before = " << sv(KEb) << " J,   KE after = " << sv(KEa) << " J\n";
    cout << "        KE lost   = " << sv(KEb - KEa) << " J\n";
    cout << "Step 6: Impulse on body 1  J = m1 (v1 - u1) = " << sv(m1 * (v1 - u1)) << " N*s\n";

    solvHead("ANSWER");
    cout << "  v1 after = " << sv(v1) << " m/s\n";
    cout << "  v2 after = " << sv(v2) << " m/s\n";
    cout << "  Momentum after = " << sv(m1 * v1 + m2 * v2) << " kg*m/s (matches before: " << sv(p) << ")\n";
    cout << "  Kinetic energy lost = " << sv(KEb - KEa) << " J\n";
    solvPause();
}

// ---------------------------------------------------------------
// Main entry point (call this from main)
// ---------------------------------------------------------------
inline void numericalSolver()
{
    while (true)
    {
        cout << "\n======== NUMERICAL SOLVER (step-by-step) ========\n";
        cout << " 1. Kinematics (SUVAT)\n";
        cout << " 2. Projectile motion\n";
        cout << " 3. Forces & friction (flat surface / incline)\n";
        cout << " 4. Work, energy & power\n";
        cout << " 5. Momentum & collisions\n";
        cout << " 0. Back to main menu\n";

        int ch = solvReadChoice("Select problem type: ", 0, 5);

        switch (ch)
        {
            case 0: return;
            case 1: solveKinematics(); break;
            case 2: solveProjectile(); break;
            case 3: solveForces();     break;
            case 4: solveEnergy();     break;
            case 5: solveCollision();  break;
        }
    }
}

#endif