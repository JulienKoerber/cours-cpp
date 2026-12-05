#include "../headers/SinWave.h"
#include <cmath>

SinWaveGenerator::SinWaveGenerator()
    : TimeSeriesGenerator(0), amplitude(1.0), frequency(1.0), phase(0.0) {}

SinWaveGenerator::SinWaveGenerator(int seed, double amplitude, double frequency, double phase)
    : TimeSeriesGenerator(seed), amplitude(amplitude), frequency(frequency), phase(phase) {}

std::vector<double> SinWaveGenerator::generateTimeSeries(int size) {
    std::vector<double> series;
    if (size <= 0) return series;

    series.reserve(size);
    for (int i = 0; i < size; ++i) {
        double val = amplitude * std::sin(frequency * i + phase);
        series.push_back(val);
    }

    return series;
}
