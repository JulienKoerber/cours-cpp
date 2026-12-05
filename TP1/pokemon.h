#ifndef POKEMON_H
#define POKEMON_H

#include <string>
#include <tuple>
#include <vector>

class Card {
protected:
    std::string cardName;

public:
    Card(const std::string& name) : cardName(name) {}
    virtual ~Card() = default;
    virtual void displayInfo() const = 0;
};

class PokemonCard : public Card {
private:
    std::string pokemonType;
    std::string familyName;
    int evolutionLevel;
    int maxHP;
    int hp;
    std::vector<std::tuple<int, int, std::string, int>> attacks;

    friend class TrainerCard;
    friend class Player;

public:
    PokemonCard(const std::string& name,
                const std::string& pokemonType,
                const std::string& familyName,
                int evolutionLevel,
                int maxHP,
                int cost1, const std::string& desc1, int dmg1,
                int cost2, const std::string& desc2, int dmg2);

    void displayInfo() const override;
};

class EnergyCard : public Card {
private:
    std::string energyType;

    friend class Player;

public:
    EnergyCard(const std::string& energyType);
    void displayInfo() const override;
};

class TrainerCard : public Card {
private:
    std::string trainerEffect;

    friend class Player;

public:
    TrainerCard(const std::string& name, const std::string& trainerEffect);
    void displayInfo() const override;
    void applyEffect(std::vector<PokemonCard*>& actionCards) const;
};

class Player {
private:
    std::string playerName;
    std::vector<Card*> benchCards;
    std::vector<PokemonCard*> actionCards;

public:
    Player(const std::string& playerName);

    void addCardToBench(Card* card);
    void activatePokemonCard(int benchIndex);
    void attachEnergyCard(int actionIndex, int benchIndex);
    void displayBench() const;
    void displayAction() const;
    void attack(int attackerIndex, int attackIndex, Player& targetPlayer, int targetIndex);
    void useTrainer(int benchIndex);
};

#endif
