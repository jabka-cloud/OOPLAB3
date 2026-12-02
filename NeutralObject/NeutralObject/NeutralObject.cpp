#include "NeutralObject.h"
#include <iostream>

void NeutralObject::setStrategy(UnitType type, std::shared_ptr<IInteractionStrategy> strategy) {
    strategies[type] = std::move(strategy);
}

bool NeutralObject::applyStrategy(Unit& unit) {
    if (isUsed) {
        return false; // Повторно объект не срабатывает
    }

    UnitType type = unit.getUnitType();
    auto it = strategies.find(type);

    if (it != strategies.end() && it->second) {
        it->second->execute(unit);
        isUsed = true;
        return true;
    }

    return false;
}
