#ifndef TEMPERATURE_H
#define TEMPERATURE_H
#include "sensor.h"

class Temperature : public Sensor {
private:
    int measurementRange;
public:
    Temperature();
    Temperature(std::string sensorID, std::string model, std::string location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder, int measurementRange);

    std::string getType() const override {
        return "Temperature";
    }
    void printInfo();
};

#endif