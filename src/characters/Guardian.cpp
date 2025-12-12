#include "Guardian.h"
#include "../core/Player.h"

Guardian::Guardian() : immunityUsedThisLevel(false) {
    name = "Guardian";
    abilityDescription = "First wrong answer per level is free";
}

std::string Guardian::getName() const {
    return name;
}

std::string Guardian::getAbilityDescription() const {
    return abilityDescription;
}

void Guardian::applyAbility(Player& player) const {
    // Ability is passive - handled in onWrongAnswer
}

bool Guardian::onWrongAnswer(Player& player) {
    if (!immunityUsedThisLevel) {
        // First wrong answer - use immunity
        immunityUsedThisLevel = true;
        return false; // Don't deduct life
    }
    // Subsequent wrong answers cost life
    return true;
}

void Guardian::resetImmunity() {
    immunityUsedThisLevel = false;
}
