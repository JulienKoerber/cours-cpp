#include<iostream>
#include<vector>
#include<map>

using namespace std;

void countFrequencyBruteForce(const vector<int>& numbers) {
    for (int i = 0; i < numbers.size(); ++i) {
        bool alreadySeen = false;

        for (int k = 0; k < i; ++k) { // On vérifie si ce nombre est déjà apparu avant
            if (numbers[i] == numbers[k]) { // Si le nombre actuel est égal à un nombre situé avant lui
                alreadySeen = true; // On indique qu'on l'a déjà vu
                break;
            }
        }
        if (alreadySeen) continue;
        
        int count = 0; //Compteur d'occurence

        // On parcourt tout le tableau pour compter le nombre de fois où il apparaît
        for (int j = 0; j < numbers.size(); ++j) {
            // Si on retrouve le même nombre
            if (numbers[i] == numbers[j]) {
                count++;
            }
        }
        cout << numbers[i] << ": " << count << " times" << endl;
    }
}

map<int, int> countFrequencyoptimal(const vector<int>& numbers2) {
    map<int, int> freqMap; //Création de la map vide avec 'nom' : 'fréquence'
    for (int num : numbers2) {
        freqMap[num]++;
    }
    return freqMap;
}


int main() {
    vector<int> numbers = {1, 2, 3, 2, 4, 1, 5, 5, 6, 9, 9, 9};
    vector<int> numbers2 = {3, 4, 2, 2, 2, 2};

    //Test de countFrequencyBruteForce
    cout << "Frequency (Brute Force): " <<endl;
    countFrequencyBruteForce(numbers);

    //Test de countFrequencyOptimal
    cout << "\n Frequency (Optimal): " << endl;
    map<int, int> frequencyMapOptimal = countFrequencyoptimal(numbers2);
    for (const auto& entry : frequencyMapOptimal) {
        cout << entry.first << ": " << entry.second << " times" << endl;
    }
    return 0;
}