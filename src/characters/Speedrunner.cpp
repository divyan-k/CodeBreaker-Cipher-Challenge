#include "Speedrunner.h"
#include "../core/Player.h"

Speedrunner::Speedrunner() {
    name = "Speedrunner";
    abilityDescription = "20% score bonus for fast completion";
}

std::string Speedrunner::getName() const {
    return name;
}

std::string Speedrunner::getAbilityDescription() const {
    return abilityDescription;
}

void Speedrunner::applyAbility(Player& player) const {
    // Ability is passive - score multiplier applied automatically
}

bool Speedrunner::onWrongAnswer(Player& player) {
    // No special behavior on wrong answer
    return true;
}

float Speedrunner::getScoreMultiplier() const {
    return 1.2f; // 20% bonus
}
