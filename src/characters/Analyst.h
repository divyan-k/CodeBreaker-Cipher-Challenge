#pragma once
#include "Character.h"

class Analyst : public Character {
public:
    Analyst();
    
    std::string getName() const override;
    std::string getAbilityDescription() const override;
    void applyAbility(Player& player) const override;
    bool onWrongAnswer(Player& player) override;
    int getExtraHints() const override;
};
