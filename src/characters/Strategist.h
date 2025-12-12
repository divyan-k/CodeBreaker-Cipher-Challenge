#pragma once
#include "Character.h"

class Strategist : public Character {
public:
    Strategist();
    
    std::string getName() const override;
    std::string getAbilityDescription() const override;
    void applyAbility(Player& player) const override;
    bool onWrongAnswer(Player& player) override;
};
