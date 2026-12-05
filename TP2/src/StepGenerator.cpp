#include "../headers/StepGenerator.h"
#include <cstdlib>

StepGenerator::StepGenerator() : TimeSeriesGenerator(0) {}

StepGenerator::StepGenerator(int seed) : TimeSeriesGenerator(seed) {}

std::vector<double> StepGenerator::generateTimeSeries(int size) {
    std::vector<double> series;
    if (size <= 0) return series;

    series.reserve(size);
    std::srand(seed);

    double currentVal = 0.0;
    series.push_back(currentVal);

    for (int i = 1; i < size; ++i) {
        if (std::rand() % 2 == 0) {
            currentVal = static_cast<double>(std::rand() % 101);
        }
        series.push_back(currentVal);
    }

    return series;
}
