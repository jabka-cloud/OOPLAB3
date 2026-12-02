#pragma once
#include <memory>
#include <string>
#include <vector>
#include "GameField.h"
#include "TerrainMap.h"
#include "Base.h"
#include "NeutralObject.h"
#include "InfantryFactory.h"
#include "ArcherFactory.h"
#include "CavalryFactory.h"

class GameMediator {
private:
    GameField& field_;
    TerrainMap& terrainMap_;
    Base& base_;
    std::vector<std::unique_ptr<NeutralObject>>& neutralObjects_;

    InfantryFactory infantryFactory_;
    ArcherFactory archerFactory_;
    CavalryFactory cavalryFactory_;

    UnitType resolveUnitType(const std::string& typeName) const;
    const UnitFactory& selectFactory(UnitType type) const;
    NeutralObject* findNeutralAt(int x, int y) const;
    std::string applyNeutralInteraction(Unit& unit, NeutralObject& obj);

public:
    GameMediator(GameField& field,
                 TerrainMap& map,
                 Base& base,
                 std::vector<std::unique_ptr<NeutralObject>>& objects);

    std::string createUnit(const std::string& typeName, int x, int y, bool payFromBase);
    std::string produceUnitFromBuilding(const std::string& typeName, int buildingId);
    std::string moveUnit(int unitId, int newX, int newY);
    std::string attackUnit(int attackerId, int targetId);
    std::string collectResource(int unitId, const std::string& source);
    std::string healTarget(int healerId, int targetId);
    std::string buildStructure(const std::string& buildingType, int x, int y, int cost);
    std::string researchUpgrade(const std::string& upgradeName, int cost);
    std::string distributeResources(const std::string& resourceType, const std::string& target, int amount);
    std::string getStats(const std::string& filter = "") const;
};
