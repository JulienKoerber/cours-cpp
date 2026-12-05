#ifndef TIMESERIESDATASET_H
#define TIMESERIESDATASET_H
#include <vector>

class TimeSeriesDataset {
private:
    bool znormalize;
    bool isTrain;
    std::vector<double> data;
    std::vector<int> labels;
    int maxLength;
    int numberOfSamples;

public:
    TimeSeriesDataset();
    TimeSeriesDataset(bool znormalize, bool isTrain);
    ~TimeSeriesDataset();
    bool getZnormalize() const;
    bool getIsTrain() const;
    const std::vector<double>& getData() const;
    const std::vector<int>& getLabels() const;
    int getMaxLength() const;
    int getNumberOfSamples() const;
    void addTimeSeries(const std::vector<double>& series, int label = -1);


};

#endif