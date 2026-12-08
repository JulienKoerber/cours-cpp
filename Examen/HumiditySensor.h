#ifndef HUMIDITYSENSOR_H
#define HUMIDITYSENSOR_H
#include "sensor.h"

class Humidity : public Sensor {
private:
    int accuracyPercent;
public:
    Humidity();
    Humidity(std::string sensorID, std::string model, std::string location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int accuracyPercent);
};

#endif