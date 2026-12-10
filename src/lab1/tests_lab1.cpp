#include "length.h"
#include <iostream>

static bool close(double a, double b) {
    double d = a - b;
    if (d < 0) d = -d;
    return d < 1e-9;
}

int RunTestsLab1() {
    int failed = 0;
    if (!close(MmToM(1500), 1.5)) { std::cout << "FAIL MmToM\n"; failed++; }
    if (!close(CmToM(150),  1.5)) { std::cout << "FAIL CmToM\n"; failed++; }
    if (!close(DmToM(15),   1.5)) { std::cout << "FAIL DmToM\n"; failed++; }
    if (!close(MToKm(1500), 1.5)) { std::cout << "FAIL MToKm\n"; failed++; }
    if (!close(MmToM(0),    0.0)) { std::cout << "FAIL zero\n";  failed++; }

    if (failed) { std::cout << "Lab1: " << failed << " failed\n"; return 1; }
    std::cout << "Lab1: all passed\n";
    return 0;
}