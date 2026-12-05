#include "../headers/Similarite.h"
#include <cmath>
#include <vector>
#include <limits>
#include <algorithm>

double euclidean_distance(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size()) {
        return -1.0;
    }
    double sum = 0.0;
    for (int i = 0; i < static_cast<int>(x.size()); i++) {
        double diff = x[i] - y[i];
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

//distance DTW
double dtw_distance(const std::vector<double>& x, const std::vector<double>& y) {
    int n = static_cast<int>(x.size());
    int m = static_cast<int>(y.size());
    if (n == 0 || m == 0) {
        return -1.0;
    }

    const double INF = std::numeric_limits<double>::infinity();
    std::vector<std::vector<double>> D(n + 1, std::vector<double>(m + 1, INF));
    D[0][0] = 0.0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            double d = (x[i - 1] - y[j - 1]) * (x[i - 1] - y[j - 1]);
            double minPrev = std::min({D[i][j - 1], D[i - 1][j], D[i - 1][j - 1]});
            D[i][j] = d + minPrev;
        }
    }

    return std::sqrt(D[n][m]);
}