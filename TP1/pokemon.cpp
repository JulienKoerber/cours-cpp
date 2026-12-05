#include "pokemon.h"
#include <iostream>
using namespace std;

PokemonCard::PokemonCard(const string& n, const string& t, const string& f, int lv, int hpMax,
                         int c1, const string& d1, int dmg1, int c2, const string& d2, int dmg2)
    : Card(n), pokemonType(t), familyName(f), evolutionLevel(lv), maxHP(hpMax), hp(hpMax) {
    attacks.emplace_back(c1, 0, d1, dmg1);
    attacks.emplace_back(c2, 0, d2, dmg2);
}

void PokemonCard::displayInfo() const {
    cout << "Pokemon Card - Name: " << cardName << ", Type: " << pokemonType
         << ", Evolution Level: " << evolutionLevel << " of the family \"" << familyName
         << ", HP: " << hp << "\"\nAttacks:\n";
    for (size_t i = 0; i < attacks.size(); ++i) {
        auto& a = attacks[i];
        cout << "Attack #" << i << ":\nAttack cost: " << get<0>(a)
             << "\nAttack current energy storage: " << get<1>(a)
             << "\nAttack description: " << get<2>(a)
             << "\nAttack damage: " << get<3>(a) << "\n";
    }
    cout << "Only 2 attacks exist.\n";
}

EnergyCard::EnergyCard(const string& t) : Card("Energy"), energyType(t) {}
void EnergyCard::displayInfo() const { cout << "Energy Card - Type: " << energyType << "\n"; }

TrainerCard::TrainerCard(const string& n, const string& eff) : Card(n), trainerEffect(eff) {}
void TrainerCard::displayInfo() const { cout << "Trainer Card - Name: " << cardName << ", Effect: " << trainerEffect << "\n"; }
void TrainerCard::applyEffect(vector<PokemonCard*>& actionCards) const {
    if (trainerEffect == "heal all your action pokemon")
        for (auto* p : actionCards) p->hp = p->maxHP;
}

Player::Player(const string& n) : playerName(n) {}
void Player::addCardToBench(Card* c) { benchCards.push_back(c); }

void Player::activatePokemonCard(int i) {
    if (auto* p = dynamic_cast<PokemonCard*>(benchCards[i])) {
        cout << playerName << " is activating a Pokemon Card: " << p->cardName << "\n";
        actionCards.push_back(p);
        benchCards.erase(benchCards.begin() + i);
    }
}

void Player::attachEnergyCard(int aIdx, int bIdx) {
    auto* e = dynamic_cast<EnergyCard*>(benchCards[bIdx]);
    auto* p = actionCards[aIdx];
    if (e && p) {
        cout << playerName << " is attaching Energy Card of type " << e->energyType << " to the Pokemon " << p->cardName << "\n";
        for (auto& atk : p->attacks) get<1>(atk)++;
        benchCards.erase(benchCards.begin() + bIdx);
    }
}

void Player::displayBench() const { cout << "Bench cards for Player " << playerName << ":\n"; for (auto* c : benchCards) c->displayInfo(); }
void Player::displayAction() const { cout << "Action cards for Player " << playerName << ":\n"; for (auto* p : actionCards) p->displayInfo(); }

void Player::attack(int aIdx, int atkIdx, Player& tgt, int tIdx) {
    auto* p1 = actionCards[aIdx];
    auto* p2 = tgt.actionCards[tIdx];
    auto& a = p1->attacks[atkIdx];
    if (get<1>(a) >= get<0>(a)) {
        cout << playerName << " attacking " << tgt.playerName << "'s Pokemon " << p2->cardName
             << " with the Pokemon " << p1->cardName << " with its attack: " << get<2>(a)
             << "\nReducing " << get<3>(a) << " from " << tgt.playerName << "'s Pokemon's HP\n";
        p2->hp -= get<3>(a);
        cout << "Pokemon " << p2->cardName << (p2->hp > 0 ? " is still alive\n" : " is dead\n");
    }
}

void Player::useTrainer(int i) {
    if (auto* t = dynamic_cast<TrainerCard*>(benchCards[i])) {
        cout << playerName << " is using the Trainer Card to \"" << t->trainerEffect << "\"\n";
        t->applyEffect(actionCards);
        benchCards.erase(benchCards.begin() + i);
    }
}