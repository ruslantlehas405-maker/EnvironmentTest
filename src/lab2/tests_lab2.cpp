#include "mass.h"
#include <iostream>
#include <stdexcept>

static bool close(double a, double b) {
    double d = a - b;
    if (d < 0) d = -d;
    return d < 1e-9;
}

int RunTestsLab2() {
    int failed = 0;
    if (!close(MgToKg(500000), 0.5))       { std::cout << "FAIL MgToKg\n"; failed++; }
    if (!close(GToKg(2500),    2.5))       { std::cout << "FAIL GToKg\n";  failed++; }
    if (!close(KgToT(3000),    3.0))       { std::cout << "FAIL KgToT\n";  failed++; }
    if (!close(TToKg(1.2),     1200.0))    { std::cout << "FAIL TToKg\n";  failed++; }
    if (!close(LbToKg(10),     4.5359237)) { std::cout << "FAIL LbToKg\n"; failed++; }
    if (!close(GToKg(0),       0.0))       { std::cout << "FAIL zero\n";   failed++; }

    bool thrown = false;
    try { GToKg(-1); } catch (const std::invalid_argument&) { thrown = true; }
    if (!thrown) { std::cout << "FAIL negative\n"; failed++; }

    if (failed) { std::cout << "Lab2: " << failed << " failed\n"; return 1; }
    std::cout << "Lab2: all passed\n";
    return 0;
}