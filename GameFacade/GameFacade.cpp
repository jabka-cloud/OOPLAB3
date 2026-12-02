#include "GameFacade.h"

GameFacade::GameFacade(GameField& field,
                       TerrainMap& map,
                       Base& base,
                       std::vector<std::unique_ptr<NeutralObject>>& objects)
    : mediator_(field, map, base, objects) {
    auto createH = std::make_unique<CreateHandler>(*this);
    auto moveH = std::make_unique<MoveHandler>(*this);
    auto attackH = std::make_unique<AttackHandler>(*this);
    auto collectH = std::make_unique<CollectHandler>(*this);
    auto healH = std::make_unique<HealHandler>(*this);
    auto buildH = std::make_unique<BuildHandler>(*this);
    auto researchH = std::make_unique<ResearchHandler>(*this);
    auto produceH = std::make_unique<ProduceHandler>(*this);
    auto distH = std::make_unique<DistributeHandler>(*this);
    auto statsH = std::make_unique<StatsHandler>(*this);

    createH->setNext(std::move(moveH))
           ->setNext(std::move(attackH))
           ->setNext(std::move(collectH))
           ->setNext(std::move(healH))
           ->setNext(std::move(buildH))
           ->setNext(std::move(researchH))
           ->setNext(std::move(produceH))
           ->setNext(std::move(distH))
           ->setNext(std::move(statsH));

    chainHead_ = std::move(createH);
}

std::string GameFacade::processInput(std::string& input) {
    if (!chainHead_) {
        return "[ERROR] Цепочка обработчиков не инициализирована.";
    }
    return chainHead_->handle(input);
}

std::string GameFacade::createUnit(const std::string& typeName, int x, int y) {
    return mediator_.createUnit(typeName, x, y, false);
}

std::string GameFacade::moveUnit(int unitId, int x, int y) {
    return mediator_.moveUnit(unitId, x, y);
}

std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attackUnit(attackerId, targetId);
}

std::string GameFacade::collectResource(int unitId, const std::string& source) {
    return mediator_.collectResource(unitId, source);
}

std::string GameFacade::heal(int healerId, int targetId) {
    return mediator_.healTarget(healerId, targetId);
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildStructure(buildingType, x, y, 60);
}

std::string GameFacade::research(const std::string& upgradeName) {
    return mediator_.researchUpgrade(upgradeName, 80);
}

std::string GameFacade::distributeResources(const std::string& resourceType, const std::string& target, int amount) {
    return mediator_.distributeResources(resourceType, target, amount);
}

std::string GameFacade::produceUnit(const std::string& typeName, int buildingId) {
    return mediator_.produceUnitFromBuilding(typeName, buildingId);
}

std::string GameFacade::getStats(const std::string& filter) const {
    return mediator_.getStats(filter);
}
