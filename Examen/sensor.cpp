#include "sensor.h"
#include <iostream>
using namespace std;

Sensor::Sensor():
    sensorID(""), model(""), location(""), installationYear(0), samplingRateHz(0.0), powerDrawMw(0.0), isOutOfOrder(false){}

Sensor::Sensor(string sensorID, string model, string location, int installationYear, double samplingRateHz, double powerDrawMw, bool isOutOfOrder):
    sensorID(sensorID), model(model), location(location), installationYear(installationYear), samplingRateHz(samplingRateHz), powerDrawMw(powerDrawMw), isOutOfOrder(isOutOfOrder) {}

void Sensor::calibrate() {
        if (isOutOfOrder == true) {
            cout << "Sensor " << sensorID << " is out of order \n";
        } 
        else {
            cout << "calibrating sensor " << sensorID << "at" 
            << samplingRateHz << "Hz \n";
        }
    }

string Sensor::getSensorID() const { return sensorID; }
void Sensor::setSensorID(const std::string& sensorID) { this->sensorID = sensorID; }

string Sensor::getModel() const { return model;}
void Sensor::setModel(const std::string& model) { this -> model = model;}

string Sensor::getLocation() const { return location; }
void Sensor::setLocation(const std::string& location) { this -> location = location;}

int Sensor::getInstallationYear() const {return installationYear;}
void Sensor::setInstallationYear(const int&location) {this-> installationYear = installationYear;}

double Sensor::getSamplingRateHz() const {return samplingRateHz;}
void Sensor::setSamplingRateHz(const double& samplingRateHz) { this->samplingRateHz = samplingRateHz;}

double Sensor::getPowerDrawMw() const {return powerDrawMw;}
void Sensor::setPowerDrawMw(const double& powerDrawMw) {this -> powerDrawMw = powerDrawMw;}

bool Sensor::getIsOutOfOrder() const {return isOutOfOrder;}
void Sensor::setIsOutOfOrder(const bool&isOutOfOrder) {this ->isOutOfOrder = isOutOfOrder;}