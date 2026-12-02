#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "GameField.h"
#include "TerrainMap.h"
#include "Base.h"
#include "NeutralObject.h"
#include "TreasureChest.h"
#include "Trap.h"
#include "GameFacade.h"
#ifdef _WIN32
#include <windows.h>
#endif

void execAndLog(GameFacade& facade, std::string cmd) {
    std::cout << "\n> " << cmd << "\n" << facade.processInput(cmd) << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    GameField field(10, 10, 20);
    TerrainMap terrainMap(10, 10);
    Base base(500, 300, 10, 0, 0, 20, 200);

    std::vector<std::unique_ptr<NeutralObject>> neutralObjects;
    auto chest = std::make_unique<TreasureChest>(&base, 100);
    chest->setPosition({5, 6});
    neutralObjects.push_back(std::move(chest));

    auto trap = std::make_unique<Trap>(30);
    trap->setPosition({7, 7});
    neutralObjects.push_back(std::move(trap));

    GameFacade facade(field, terrainMap, base, neutralObjects);

    std::cout << "=== ЭТАП 5: ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ===\n";

    // Сценарий 1: создание юнитов и общая статистика
    execAndLog(facade, "create unit infantry at 5,5");
    execAndLog(facade, "create unit archer at 6,5");
    execAndLog(facade, "stats");

    // Сценарий 2: перемещение, атака и лечение
    execAndLog(facade, "move unit 1 to 5,6");
    execAndLog(facade, "attack unit 1 target 2");
    execAndLog(facade, "heal unit 1 target 2");

    // Сценарий 3: строительство здания, исследование и производство юнита
    execAndLog(facade, "build barracks at 3,3");
    execAndLog(facade, "research attack_upgrade");
    execAndLog(facade, "produce infantry in 1");

    // Сценарий 4: сбор ресурсов, распределение и фильтрованная статистика
    execAndLog(facade, "collect unit 1 from 1");
    execAndLog(facade, "distribute wood to barracks 50");
    execAndLog(facade, "stats resources");
    execAndLog(facade, "stats buildings");
    execAndLog(facade, "stats units");

    // Интерактивный цикл консольного ввода
    std::cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'exit' для выхода) ===\n";
    std::string input;
    while (true) {
        std::cout << "\nКоманда > ";
        if (!std::getline(std::cin, input) || input == "exit") {
            break;
        }
        execAndLog(facade, input);
    }

    return 0;
}
