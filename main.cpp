#include "DeliverySystem.hpp"
#include "EventGenerator.hpp"

#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
	std::cout << "=== COURIER DISPATCH SIMULATION (CITY N) ===\n\n";

	const std::string scenarioPath = (argc > 1) ? argv[1] : "events.txt";

	DeliverySystem system;
	EventGenerator generator;

	if (!generator.RunFile(scenarioPath, system))
	{
		std::cout << "[INFO] File '" << scenarioPath
			<< "' not found, running built-in demonstration scenario...\n\n";

		const std::vector<std::string> fallbackScenario{
			"REGISTER_COURIER Bicycle Alex NorthWest 0 0",
			"REGISTER_COURIER Auto Max NorthWest 1 1",
			"REGISTER_FCLIENT Vlad NorthWest 2 2",
			"REGISTER_UCLIENT OfficeNW NorthWest 3 4",
			"ROAD_CLOSE 0 0 1 0",
			"ROAD_CLOSE 0 0 0 1", // проверка Правила 5 (ошибка квартала)
			"ORDER Vlad 6.0 1 InvalidExpress", // проверка Правила (физлицу нельзя express)
			"ORDER OfficeNW RANDOM RANDOM Random office supply",
			"DECLINE Max LAST", // Сценарий Б: отказ мото/авто
			"COMPLETE Alex LAST",
			"CLIENT_OFFLINE OfficeNW",
			"COURIER_OFFLINE Alex",
			"COURIER_OFFLINE Max",
			"ORDER OfficeNW 10.0 0 Monitors", // Сценарий В: 0 курьеров -> высокий спрос
			"ORDER_AT OfficeNW 4 4 15.0 0 Printers",
			"COURIER_ONLINE Alex",
			"COMPLETE Alex 3",
			"COMPLETE Alex 4"
		};

		generator.RunLines(fallbackScenario, system);
	}

	system.PrintSummary();
	EventGenerator::PrintObserverReport(system);

	return 0;
}
