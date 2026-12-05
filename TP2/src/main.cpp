#include "../headers/GaussianGenerator.h"
#include "../headers/Similarite.h"
#include "../headers/SinWave.h"
#include "../headers/StepGenerator.h"
#include "../headers/TimeSeriesDataset.h"
#include "../headers/TimeSeriesGenerator.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {
    // 1. Création des datasets (Question 5)
    TimeSeriesDataset trainData(false, true), testData(false, false);

    // 2. Instanciation des générateurs (Questions 2, 3 et 4)
    GaussianGenerator gsg;
    SinWaveGenerator swg;
    StepGenerator stg;

    // 3. Génération et ajout des séries d'entraînement (Questions 1 à 5)
    vector<double> gaussian1 = gsg.generateTimeSeries(11);
    trainData.addTimeSeries(gaussian1, 0);

    vector<double> gaussian2 = gsg.generateTimeSeries(11);
    trainData.addTimeSeries(gaussian2, 0);

    vector<double> sin1 = swg.generateTimeSeries(11);
    trainData.addTimeSeries(sin1, 1);

    vector<double> sin2 = swg.generateTimeSeries(11);
    trainData.addTimeSeries(sin2, 1);

    vector<double> step1 = stg.generateTimeSeries(11);
    trainData.addTimeSeries(step1, 2);

    vector<double> step2 = stg.generateTimeSeries(11);
    trainData.addTimeSeries(step2, 2);

    // 4. Ajout des séries de test (Question 5)
    vector<int> ground_truth;
    testData.addTimeSeries(gsg.generateTimeSeries(11));
    ground_truth.push_back(0);

    testData.addTimeSeries(swg.generateTimeSeries(11));
    ground_truth.push_back(1);

    testData.addTimeSeries(stg.generateTimeSeries(11));
    ground_truth.push_back(2);

    // 5. Affichage d'une série (Question 1) et test de la distance euclidienne (Question 6)
    cout << "Serie gaussian1 : ";
    TimeSeriesGenerator::printTimeSeries(gaussian1);

    cout << "Distance euclidienne (gaussian1, gaussian2) : "
         << euclidean_distance(gaussian1, gaussian2) << endl;

    cout << "Distance euclidienne (gaussian1, sin1) : "
         << euclidean_distance(gaussian1, sin1) << endl;

    cout << "Nombre d'echantillons dans trainData : "
         << trainData.getNumberOfSamples() << endl;

    cout << "Distance DTW (gaussian1, gaussian2) : "
         << dtw_distance(gaussian1, gaussian2) << endl;

    cout << "Distance DTW (gaussian1, sin1) : "
         << dtw_distance(gaussian1, sin1) << endl;

    return 0;
}
