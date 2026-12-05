#include "../headers/TimeSeriesDataset.h"
#include <cmath>

TimeSeriesDataset::TimeSeriesDataset()
    : znormalize(false), isTrain(false), maxLength(0), numberOfSamples(0) {}

TimeSeriesDataset::TimeSeriesDataset(bool znormalize, bool isTrain)
    : znormalize(znormalize), isTrain(isTrain), maxLength(0), numberOfSamples(0) {}

TimeSeriesDataset::~TimeSeriesDataset() {}

void TimeSeriesDataset::addTimeSeries(const std::vector<double>& series, int label) {
    int n = series.size();
    std::vector<double> s = series;

    if (znormalize && n > 0) {
        double somme = 0.0;
        for (int i = 0; i < n; i++) {
            somme += s[i];
        }
        double moyenne = somme / n;

        double sommeCarres = 0.0;
        for (int i = 0; i < n; i++) {
            double diff = s[i] - moyenne;
            sommeCarres += diff * diff;
        }
        double ecartType = std::sqrt(sommeCarres / n);

        if (ecartType != 0.0) {
            for (int i = 0; i < n; i++) {
                s[i] = (s[i] - moyenne) / ecartType;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        data.push_back(s[i]);
    }
    labels.push_back(label);
    numberOfSamples++;
    if (n > maxLength) {
        maxLength = n;
    }
}

bool TimeSeriesDataset::getZnormalize() const { return znormalize; }
bool TimeSeriesDataset::getIsTrain() const { return isTrain; }
const std::vector<double>& TimeSeriesDataset::getData() const { return data; }
const std::vector<int>& TimeSeriesDataset::getLabels() const { return labels; }
int TimeSeriesDataset::getMaxLength() const { return maxLength; }
int TimeSeriesDataset::getNumberOfSamples() const { return numberOfSamples; }
