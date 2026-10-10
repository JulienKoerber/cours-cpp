#ifndef SEARCH_ALGO_H
#define SEARCH_ALGO_H

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

// Classe de base SearchingAlgorithm
class SearchingAlgorithm {
protected:
    int numberComparisons; // Compte les comparaisons pour une recherche

public:
    // Variables statiques globales
    static int totalComparisons;
    static int totalSearch;
    static double averageComparisons;

    // Constructeur par défaut
    SearchingAlgorithm();

    // Destructeur virtuel
    virtual ~SearchingAlgorithm();

    // Fonction virtuelle pure search
    virtual int search(const std::vector<int>& vec, int target) = 0;

    // Fonction DisplaySearchResults
    void DisplaySearchResults(std::ostream& os, int results, int target);
};

// Déclarations des 3 algorithmes de recherche qui héritent de SearchingAlgorithm

class LinearSearch : public SearchingAlgorithm {
public:
    int search(const std::vector<int>& vec, int target) override;
};

class JumpSearch : public SearchingAlgorithm {
public:
    int search(const std::vector<int>& vec, int target) override;
};

class BinarySearch : public SearchingAlgorithm {
public:
    int search(const std::vector<int>& vec, int target) override;
};

#endif