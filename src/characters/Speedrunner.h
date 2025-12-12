#pragma once
#include "Character.h"

class Speedrunner : public Character {
public:
    Speedrunner();
    
    std::string getName() const override;
    std::string getAbilityDescription() const override;
    void applyAbility(Player& player) const override;
    bool onWrongAnswer(Player& player) override;
    float getScoreMultiplier() const override;
};
