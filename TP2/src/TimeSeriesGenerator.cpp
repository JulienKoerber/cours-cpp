#include "../headers/TimeSeriesGenerator.h"
#include <iostream>

TimeSeriesGenerator::TimeSeriesGenerator() : seed(0) {}

TimeSeriesGenerator::TimeSeriesGenerator(int seed) : seed(seed) {}

void TimeSeriesGenerator::printTimeSeries(const std::vector<double>& series) {
    for (double val : series) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}
