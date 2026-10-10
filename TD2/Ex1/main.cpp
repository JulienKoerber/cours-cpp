#include <iostream>
#include <vector>
#include "SearchAlgo.h" // On inclut le header de l'exercice 1

using namespace std;

int main() {
    cout << "=========================================" << endl;
    cout << "   TEST DES ALGORITHMES DE RECHERCHE      " << endl;
    cout << "=========================================" << endl << endl;

    // Création d'un vecteur de test (trié, indispensable pour la BinarySearch)
    vector<int> monVecteur = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int cible = 72;

    cout << "Valeur recherchee : " << cible << endl << endl;

    // --- 1. Test de la LinearSearch (Recherche linéaire) ---
    cout << "--- 1. LinearSearch ---" << endl;
    LinearSearch lSearch;
    int resLinear = lSearch.search(monVecteur, cible);
    lSearch.DisplaySearchResults(cout, resLinear, cible);
    cout << endl;

    // --- 2. Test de la JumpSearch (Recherche par saut) ---
    cout << "--- 2. JumpSearch ---" << endl;
    JumpSearch jSearch;
    int resJump = jSearch.search(monVecteur, cible);
    jSearch.DisplaySearchResults(cout, resJump, cible);
    cout << endl;

    // --- 3. Test de la BinarySearch (Recherche binaire) ---
    cout << "--- 3. BinarySearch ---" << endl;
    BinarySearch bSearch;
    int resBinary = bSearch.search(monVecteur, cible);
    bSearch.DisplaySearchResults(cout, resBinary, cible);
    cout << endl;

    // --- 4. Affichage des statistiques globales (Variables statiques) ---
    cout << "=========================================" << endl;
    cout << "          STATISTIQUES GLOBALES          " << endl;
    cout << "=========================================" << endl;
    cout << "Nombre total de recherches effectuees : " << SearchingAlgorithm::totalSearch << endl;
    cout << "Nombre total de comparaisons cumulees : " << SearchingAlgorithm::totalComparisons << endl;
    cout << "Moyenne globale des comparaisons     : " << SearchingAlgorithm::averageComparisons << endl;

    return 0;
}
