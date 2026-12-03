#include "MassConverter.h"
#include <stdexcept>

namespace NMassConverter {

double Convert(double in, EMassConversionType ct) {
    if (in < 0.0) {
        throw std::invalid_argument("Negative input not allowed");
    }

    switch (ct) {
        case EMassConversionType::MilligramToKilogram:
            return in / 1000000.0;
        case EMassConversionType::GramToKilogram:
            return in / 1000.0;
        case EMassConversionType::KilogramToTon:
            return in / 1000.0;
        case EMassConversionType::TonToKilogram:
            return in * 1000.0;
        case EMassConversionType::PoundToKilogram:
            return in * 0.45359237;
    }

    throw std::invalid_argument("Unsupported conversion type");
}

}