#ifndef CONVERSION_H
#define CONVERSION_H

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
using namespace std;

// ---------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------
struct ConvUnit
{
    string name;      // label shown to the user
    double toBase;    // multiply by this to get the base unit
};

// Reads an int in [lo, hi], re-asking until valid
inline int convReadChoice(const string &prompt, int lo, int hi)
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

// Reads any real number
inline double convReadValue(const string &prompt)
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

// ---------------------------------------------------------------
// Temperature (not a pure multiplication, so handled separately)
// 1 = Celsius, 2 = Kelvin, 3 = Fahrenheit
// ---------------------------------------------------------------
inline void convertTemperature()
{
    cout << "\n--- Temperature Conversion ---\n";
    cout << "1. Celsius (C)\n2. Kelvin (K)\n3. Fahrenheit (F)\n";
    int from = convReadChoice("Convert FROM: ", 1, 3);
    int to   = convReadChoice("Convert TO  : ", 1, 3);
    double v = convReadValue("Enter value: ");

    // Absolute zero check
    double c;
    if (from == 1)      c = v;
    else if (from == 2) c = v - 273.15;
    else                c = (v - 32.0) * 5.0 / 9.0;

    if (c < -273.15)
    {
        cout << "Error: temperature is below absolute zero!\n";
        return;
    }

    double result;
    if (to == 1)      result = c;
    else if (to == 2) result = c + 273.15;
    else              result = c * 9.0 / 5.0 + 32.0;

    const char *sym[] = {"", "C", "K", "F"};
    cout << fixed << setprecision(4);
    cout << "\nResult: " << v << " " << sym[from] << " = " << result << " " << sym[to] << "\n";
    cout.unsetf(ios::fixed);
}

// ---------------------------------------------------------------
// Generic converter for all linear unit categories
// ---------------------------------------------------------------
inline void convertCategory(const string &title, const vector<ConvUnit> &units)
{
    int n = (int)units.size();
    cout << "\n--- " << title << " Conversion ---\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << ". " << units[i].name << "\n";

    int from = convReadChoice("Convert FROM: ", 1, n);
    int to   = convReadChoice("Convert TO  : ", 1, n);
    double v = convReadValue("Enter value: ");

    double result = v * units[from - 1].toBase / units[to - 1].toBase;

    cout << setprecision(10);
    cout << "\nResult: " << v << " " << units[from - 1].name
         << " = " << result << " " << units[to - 1].name << "\n";
    cout << setprecision(6);
}

// ---------------------------------------------------------------
// Unit tables (toBase = how many BASE units in 1 of this unit)
// ---------------------------------------------------------------
inline vector<ConvUnit> lengthUnits()      // base: metre
{
    return {
        {"Millimetre (mm)", 0.001},
        {"Centimetre (cm)", 0.01},
        {"Metre (m)",       1.0},
        {"Kilometre (km)",  1000.0},
        {"Inch (in)",       0.0254},
        {"Foot (ft)",       0.3048},
        {"Yard (yd)",       0.9144},
        {"Mile (mi)",       1609.344}
    };
}

inline vector<ConvUnit> massUnits()        // base: kilogram
{
    return {
        {"Milligram (mg)",  1e-6},
        {"Gram (g)",        0.001},
        {"Kilogram (kg)",   1.0},
        {"Tonne (t)",       1000.0},
        {"Ounce (oz)",      0.028349523125},
        {"Pound (lb)",      0.45359237},
        {"Slug",            14.5939029372}
    };
}

inline vector<ConvUnit> timeUnits()        // base: second
{
    return {
        {"Millisecond (ms)", 0.001},
        {"Second (s)",       1.0},
        {"Minute (min)",     60.0},
        {"Hour (h)",         3600.0},
        {"Day (d)",          86400.0},
        {"Week",             604800.0}
    };
}

inline vector<ConvUnit> speedUnits()       // base: m/s
{
    return {
        {"Metre/second (m/s)",     1.0},
        {"Kilometre/hour (km/h)",  1.0 / 3.6},
        {"Mile/hour (mph)",        0.44704},
        {"Foot/second (ft/s)",     0.3048},
        {"Knot (kn)",              0.514444444444}
    };
}

inline vector<ConvUnit> areaUnits()        // base: m^2
{
    return {
        {"Square centimetre (cm^2)", 1e-4},
        {"Square metre (m^2)",       1.0},
        {"Square kilometre (km^2)",  1e6},
        {"Square inch (in^2)",       0.00064516},
        {"Square foot (ft^2)",       0.09290304},
        {"Acre",                     4046.8564224},
        {"Hectare (ha)",             10000.0}
    };
}

inline vector<ConvUnit> volumeUnits()      // base: m^3
{
    return {
        {"Cubic centimetre (cm^3)", 1e-6},
        {"Millilitre (mL)",         1e-6},
        {"Litre (L)",               0.001},
        {"Cubic metre (m^3)",       1.0},
        {"Cubic inch (in^3)",       1.6387064e-5},
        {"Cubic foot (ft^3)",       0.028316846592},
        {"US Gallon (gal)",         0.003785411784}
    };
}

inline vector<ConvUnit> forceUnits()       // base: newton
{
    return {
        {"Newton (N)",              1.0},
        {"Kilonewton (kN)",         1000.0},
        {"Dyne",                    1e-5},
        {"Kilogram-force (kgf)",    9.80665},
        {"Pound-force (lbf)",       4.4482216152605}
    };
}

inline vector<ConvUnit> pressureUnits()    // base: pascal
{
    return {
        {"Pascal (Pa)",             1.0},
        {"Kilopascal (kPa)",        1000.0},
        {"Megapascal (MPa)",        1e6},
        {"Bar",                     1e5},
        {"Atmosphere (atm)",        101325.0},
        {"PSI",                     6894.757293168},
        {"mmHg (torr)",             133.322368421}
    };
}

inline vector<ConvUnit> energyUnits()      // base: joule
{
    return {
        {"Joule (J)",               1.0},
        {"Kilojoule (kJ)",          1000.0},
        {"Calorie (cal)",           4.184},
        {"Kilocalorie (kcal)",      4184.0},
        {"Watt-hour (Wh)",          3600.0},
        {"Kilowatt-hour (kWh)",     3.6e6},
        {"Electronvolt (eV)",       1.602176634e-19},
        {"BTU",                     1055.05585262},
        {"Foot-pound (ft.lbf)",     1.3558179483314}
    };
}

inline vector<ConvUnit> powerUnits()       // base: watt
{
    return {
        {"Watt (W)",                1.0},
        {"Kilowatt (kW)",           1000.0},
        {"Megawatt (MW)",           1e6},
        {"Horsepower (hp, mech.)",  745.69987158227},
        {"Metric horsepower (PS)",  735.49875},
        {"BTU/hour",                0.29307107017}
    };
}

inline vector<ConvUnit> angleUnits()       // base: radian
{
    return {
        {"Radian (rad)",            1.0},
        {"Degree (deg)",            0.017453292519943295},
        {"Gradian (grad)",          0.015707963267948967},
        {"Revolution (rev)",        6.283185307179586}
    };
}

// ---------------------------------------------------------------
// Main entry point for the converter menu (call this from main)
// ---------------------------------------------------------------
inline void unitConverter()
{
    while (true)
    {
        cout << "\n======== UNIT CONVERTER ========\n";
        cout << " 1. Temperature (C, K, F)\n";
        cout << " 2. Length\n";
        cout << " 3. Mass\n";
        cout << " 4. Time\n";
        cout << " 5. Speed\n";
        cout << " 6. Area\n";
        cout << " 7. Volume\n";
        cout << " 8. Force\n";
        cout << " 9. Pressure\n";
        cout << "10. Energy\n";
        cout << "11. Power\n";
        cout << "12. Angle\n";
        cout << " 0. Back to main menu\n";

        int ch = convReadChoice("Select category: ", 0, 12);

        switch (ch)
        {
            case 0:  return;
            case 1:  convertTemperature();                         break;
            case 2:  convertCategory("Length",   lengthUnits());   break;
            case 3:  convertCategory("Mass",     massUnits());     break;
            case 4:  convertCategory("Time",     timeUnits());     break;
            case 5:  convertCategory("Speed",    speedUnits());    break;
            case 6:  convertCategory("Area",     areaUnits());     break;
            case 7:  convertCategory("Volume",   volumeUnits());   break;
            case 8:  convertCategory("Force",    forceUnits());    break;
            case 9:  convertCategory("Pressure", pressureUnits()); break;
            case 10: convertCategory("Energy",   energyUnits());   break;
            case 11: convertCategory("Power",    powerUnits());    break;
            case 12: convertCategory("Angle",    angleUnits());    break;
        }
    }
}

#endif