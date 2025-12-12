#include "Analyst.h"
#include "../core/Player.h"

Analyst::Analyst() {
    name = "Analyst";
    abilityDescription = "Grants +1 extra hint per level";
}

std::string Analyst::getName() const {
    return name;
}

std::string Analyst::getAbilityDescription() const {
    return abilityDescription;
}

void Analyst::applyAbility(Player& player) const {
    // Ability is passive - provides extra hints (handled in getExtraHints)
}

bool Analyst::onWrongAnswer(Player& player) {
    // No special behavior on wrong answer - deduct life normally
    return true;
}

int Analyst::getExtraHints() const {
    return 1; // +1 extra hint per level
}
