#include "DeliverySystem.hpp"
#include "EventGenerator.hpp"

#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
	std::cout << "=== COURIER DISPATCH SIMULATION (CITY N) ===\n\n";

	const std::string configPath = (argc > 1) ? argv[1] : "config.txt";
	bool loaded = false;
	const GeneratorConfig config = EventGenerator::LoadConfig(configPath, loaded);

	if (loaded)
	{
		std::cout << "[OBSERVER] Loaded generator settings from '" << configPath << "'\n\n";
	}
	else
	{
		std::cout << "[OBSERVER] Config '" << configPath << "' not found, using defaults\n\n";
	}

	DeliverySystem system;
	EventGenerator generator{ config };
	generator.RunSimulation(system);

	system.PrintSummary();
	EventGenerator::PrintObserverReport(system);

	return 0;
}
