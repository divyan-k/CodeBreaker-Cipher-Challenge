#pragma once
#include "Character.h"

class Guardian : public Character {
private:
    bool immunityUsedThisLevel;

public:
    Guardian();
    
    std::string getName() const override;
    std::string getAbilityDescription() const override;
    void applyAbility(Player& player) const override;
    bool onWrongAnswer(Player& player) override;
    
    // Reset immunity for new level
    void resetImmunity();
};
