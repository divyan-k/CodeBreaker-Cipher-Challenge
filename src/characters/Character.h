#pragma once
#include <string>

class Player; // Forward declaration

class Character {
protected:
    std::string name;
    std::string abilityDescription;

public:
    virtual ~Character() = default;
    
    // Pure virtual methods
    virtual std::string getName() const = 0;
    virtual std::string getAbilityDescription() const = 0;
    
    // Apply character ability at game start
    virtual void applyAbility(Player& player) const = 0;
    
    // Called when player gives wrong answer - returns true if life should be deducted
    virtual bool onWrongAnswer(Player& player) = 0;
    
    // Score multiplier for this character (default 1.0)
    virtual float getScoreMultiplier() const { return 1.0f; }
    
    // Extra hints available (default 0)
    virtual int getExtraHints() const { return 0; }
};
