#ifndef GAUSSIANGENERATOR_H
#define GAUSSIANGENERATOR_H

#include "TimeSeriesGenerator.h"
#include <vector>

class GaussianGenerator : public TimeSeriesGenerator {
private:
    double moyenne;
    double ectype;

public:
    GaussianGenerator();
    GaussianGenerator(int seed, double moyenne, double ectype);

    std::vector<double> generateTimeSeries(int size) override;
};

#endif
