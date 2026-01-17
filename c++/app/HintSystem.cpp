#include "HintSystem.h"

HintSystem::HintSystem() : attempts(0), hint1Shown(false), hint2Shown(false) {
}

void HintSystem::setHints(const std::string& h1, const std::string& h2) {
    hint1 = h1;
    hint2 = h2;
}

void HintSystem::incrementAttempts() {
    attempts++;
    
    if (attempts >= 2 && !hint1Shown) {
        hint1Shown = true;
    }
    
    if (attempts >= 4 && !hint2Shown) {
        hint2Shown = true;
    }
}

int HintSystem::getAttempts() const {
    return attempts;
}

bool HintSystem::shouldShowHint1() const {
    return hint1Shown && !hint1.empty();
}

bool HintSystem::shouldShowHint2() const {
    return hint2Shown && !hint2.empty();
}

std::string HintSystem::getCurrentHint() const {
    if (shouldShowHint2()) {
        return "Hint 2: " + hint2;
    } else if (shouldShowHint1()) {
        return "Hint 1: " + hint1;
    }
    return "";
}

void HintSystem::reset() {
    attempts = 0;
    hint1Shown = false;
    hint2Shown = false;
}

std::string HintSystem::getHint1() const {
    return hint1;
}

std::string HintSystem::getHint2() const {
    return hint2;
}
