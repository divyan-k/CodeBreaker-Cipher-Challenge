#include "Strategist.h"
#include "../core/Player.h"

Strategist::Strategist() {
    name = "Strategist";
    abilityDescription = "Starts with +1 extra life (6 total)";
}

std::string Strategist::getName() const {
    return name;
}

std::string Strategist::getAbilityDescription() const {
    return abilityDescription;
}

void Strategist::applyAbility(Player& player) const {
    player.addLife(); // Grant +1 extra life at game start
}

bool Strategist::onWrongAnswer(Player& player) {
    // No special behavior on wrong answer
    return true;
}
