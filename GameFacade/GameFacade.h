#pragma once
#include <string>
#include <memory>
#include <vector>
#include "GameMediator.h"
#include "Handlers.h"

class GameFacade {
private:
    GameMediator mediator_;
    std::unique_ptr<Handler> chainHead_;

public:
    GameFacade(GameField& field,
               TerrainMap& map,
               Base& base,
               std::vector<std::unique_ptr<NeutralObject>>& objects);

    std::string processInput(std::string& input);

    std::string createUnit(const std::string& typeName, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, const std::string& source);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& upgradeName);
    std::string distributeResources(const std::string& resourceType, const std::string& target, int amount);
    std::string produceUnit(const std::string& typeName, int buildingId);
    std::string getStats(const std::string& filter = "") const;
};
