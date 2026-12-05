#include "../headers/GaussianGenerator.h"
#include <cmath>
#include <cstdlib>

GaussianGenerator::GaussianGenerator()
    : TimeSeriesGenerator(0), moyenne(0.0), ectype(1.0) {}

GaussianGenerator::GaussianGenerator(int seed, double moyenne, double ectype)
    : TimeSeriesGenerator(seed), moyenne(moyenne), ectype(ectype) {}

std::vector<double> GaussianGenerator::generateTimeSeries(int size) {
    constexpr double PI = 3.14159265358979323846;
    std::vector<double> series;
    if (size <= 0) return series;

    series.reserve(size);
    std::srand(seed);

    for (int i = 0; i < size; ++i) {
        double u1 = (std::rand() + 1.0) / (static_cast<double>(RAND_MAX) + 1.0);
        double u2 = (std::rand() + 1.0) / (static_cast<double>(RAND_MAX) + 1.0);

        double z = std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * PI * u2);
        series.push_back(moyenne + z * ectype);
    }

    return series;
}
