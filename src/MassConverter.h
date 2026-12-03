#pragma once

namespace NMassConverter {

enum class EMassConversionType {
    MilligramToKilogram,
    GramToKilogram,
    KilogramToTon,
    TonToKilogram,
    PoundToKilogram
};

double Convert(double in, EMassConversionType ct);

}