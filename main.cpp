#include "BaseClient.hpp"
#include "CityMap.hpp"
#include "CityTypes.hpp"
#include "DemandZone.hpp"
#include "FClient.hpp"
#include "UClient.hpp"
#include "error.hpp"
#include "kurier.hpp"
#include "zakaz.hpp"

#include <iostream>
#include <memory>

int main()
{
	std::cout << "=== COURIER SYSTEM: STEP 3 (CITY MAP, BFS & DEMAND ZONE) ===\n\n";

	CityMap city;
	std::cout << "Initial distance (0,0)->(2,2) in NorthWest: "
		<< city.FindShortestDistance(Point{ 0, 0 }, Point{ 2, 2 }, District::NorthWest) << " km\n";

	// Закрываем (0,0)-(1,0): в квартале (0,0) закрыта 1 дорога -> ок
	city.SetRoadStatus(Point{ 0, 0 }, Point{ 1, 0 }, false);

	// Пытаемся закрыть вторую дорогу того же квартала (0,0)-(0,1) -> сработает Правило 5
	try
	{
		city.SetRoadStatus(Point{ 0, 0 }, Point{ 0, 1 }, false);
	}
	catch (const RoadRuleViolationError& ex)
	{
		std::cout << "Rule 5 check: " << ex.what() << "\n";
	}

	// Закроем дорогу на пути (1,1)-(2,1) в другом квартале (1,0) и проверим маршрут
	city.SetRoadStatus(Point{ 1, 1 }, Point{ 2, 1 }, false);
	const auto path = city.FindShortestPath(Point{ 0, 0 }, Point{ 2, 1 }, District::NorthWest);
	std::cout << "Detour path (0,0)->(2,1) (" << (path.size() - 1) << " km): ";
	for (const Point& p : path)
	{
		std::cout << p << " ";
	}
	std::cout << "\n\n";

	DemandZone zone{ District::NorthWest };
	zone.UpdateDemand(2, 5); // 40%
	std::cout << zone << "\n";
	zone.UpdateDemand(4, 5); // 80%
	std::cout << zone << "\n";
	zone.UpdateDemand(2, 0); // курьеров нет
	std::cout << zone << "\n";

	return 0;
}
