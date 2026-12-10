#include "mass.h"
#include <stdexcept>

static void checkInput(double x) {
    if (x < 0) throw std::invalid_argument("negative");
}

double MgToKg(double x) { checkInput(x); return x / 1000000.0; }
double GToKg(double x)  { checkInput(x); return x / 1000.0; }
double KgToT(double x)  { checkInput(x); return x / 1000.0; }
double TToKg(double x)  { checkInput(x); return x * 1000.0; }
double LbToKg(double x) { checkInput(x); return x * 0.45359237; }