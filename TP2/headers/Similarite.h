#ifndef SIMILARITE_H
#define SIMILARITE_H

#include <vector>

double euclidean_distance(const std::vector<double>& x, const std::vector<double>& y);
double dtw_distance(const std::vector<double>& x, const std::vector<double>& y); //ajout de la distance DTW

#endif
