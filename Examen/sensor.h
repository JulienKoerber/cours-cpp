#ifndef SENSOR_H
#define SENSOR_H
#include <string>

class Sensor {
private:
    std::string sensorID;
    std::string model;
    std::string location;
    int installationYear;
    double samplingRateHz;
    double powerDrawMw;
    bool isOutOfOrder;

public:
    Sensor();
    Sensor(std::string sensorID, std::string model, std::string location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder);
    virtual ~Sensor() = default;

    std::string getSensorID() const;
    void setSensorID(const std::string& sensorID);
    std::string getModel() const;
    void setModel(const std::string& model);
    std::string getLocation() const;
    void setLocation(const std::string& location);
    int getInstallationYear() const;
    void setInstallationYear(const int& installationYear);
    double getSamplingRateHz() const;
    void setSamplingRateHz(const double& samplingRateHz);
    double getPowerDrawMw() const;
    void setPowerDrawMw(const double& powerDrawMw);
    bool getIsOutOfOrder() const;
    void setIsOutOfOrder(const bool& isOutOfOrder);

    void Sensor::calibrate() {}

    virtual std::string getType() const = 0;
    virtual void printInfo() const = 0;
};

#endif