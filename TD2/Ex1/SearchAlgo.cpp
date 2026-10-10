#include "SearchAlgo.h"
#include <cmath>
#include <algorithm>

using namespace std;

// Initialisation des variables statiques
int SearchingAlgorithm::totalComparisons = 0;
int SearchingAlgorithm::totalSearch = 0;
double SearchingAlgorithm::averageComparisons = 0.0;

// Constructeur et Destructeur de la classe
SearchingAlgorithm::SearchingAlgorithm() {
    numberComparisons = 0; // Initialise le compteur de comparaisons à 0
}

SearchingAlgorithm::~SearchingAlgorithm() {}

// Implémentation de DisplaySearchResults
void SearchingAlgorithm::DisplaySearchResults(std::ostream& os, int results, int target) {
    totalComparisons += numberComparisons; // Ajoute les comparaisons de cette recherche au total
    totalSearch++; // Incrémente le nombre total de recherches
    
    if (totalSearch > 0) {
        averageComparisons = static_cast<double>(totalComparisons) / totalSearch; // Met à jour la moyenne
    }
    
    os << "Cible recherchee : " << target 
       << " | Indice trouve (results) : " << results 
       << " | Comparaisons (cette recherche) : " << numberComparisons 
       << " | Moyenne globale : " << averageComparisons << endl;
}

// Implémentation des 3 algos

// LinearSearch
int LinearSearch::search(const vector<int>& vec, int target) {
    numberComparisons = 0;
    for (size_t i = 0; i < vec.size(); ++i) {
        numberComparisons++;
        if (vec[i] == target) {
            return static_cast<int>(i); // Retourne l'indice
        }
    }
    return 1; // Retourne 1 si rien n'est trouvé
}

// JumpSearch
int JumpSearch::search(const vector<int>& vec, int target) {
    numberComparisons = 0;
    int n = static_cast<int>(vec.size());
    if (n == 0) return 1;

    int step = sqrt(n);
    int prev = 0;

    // Sauter des blocs tant que la cible est plus grande que le dernier élément du bloc
    while (prev < n && vec[min(step, n) - 1] < target) {
        numberComparisons++;
        prev = step;
        step += sqrt(n);
        if (prev >= n) return 1;
    }

    // Recherche linéaire dans le bloc identifié
    while (prev < n && prev < step) {
        numberComparisons++;
        if (vec[prev] == target) {
            return prev;
        }
        prev++;
    }
    return 1; // Non trouvé
}

// BinarySearch
int BinarySearch::search(const std::vector<int>& vec, int target) {
    numberComparisons = 0;
    int left = 0;
    int right = static_cast<int>(vec.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        numberComparisons++;

        if (vec[mid] == target) {
            return mid; // Trouvé au milieu
        }
        
        numberComparisons++;
        if (vec[mid] < target) {
            left = mid + 1; // Chercher dans la moitié droite
        } else {
            right = mid - 1; // Chercher dans la moitié gauche
        }
    }
    return 1; // Non trouvé
}
