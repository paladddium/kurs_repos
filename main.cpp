#include "BaseClient.hpp"
#include "BaseCourier.hpp"
#include "CityTypes.hpp"
#include "FClient.hpp"
#include "FootBikeCourier.hpp"
#include "MotoAutoCourier.hpp"
#include "UClient.hpp"
#include "error.hpp"
#include "rubles.hpp"
#include "zakaz.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main()
{
	std::cout << "=== COURIER SYSTEM: STEP 4 (COURIER HIERARCHY) ===\n\n";

	auto corp = std::make_unique<UClient>("Office NW", District::NorthWest, Point{ 3, 4 });
	auto expressOrder = corp->MakeZakaz(12.0, true, "Urgent contract");
	auto regularOrder = corp->MakeZakaz(4.0, false, "Coffee");

	std::vector<std::unique_ptr<BaseCourier>> couriers;
	couriers.push_back(std::make_unique<FootBikeCourier>(
		"Alex", TransportType::Bicycle, District::NorthWest, Point{ 0, 0 }));
	couriers.push_back(std::make_unique<MotoAutoCourier>(
		"Max", TransportType::Auto, District::NorthWest, Point{ 1, 1 }));

	for (const auto& c : couriers)
	{
		std::cout << *c << "\n";
	}
	std::cout << "\n";

	std::cout << "Bike takes express? " << std::boolalpha << couriers[0]->TakeOrder(expressOrder) << "\n";
	std::cout << "Bike takes regular? " << couriers[0]->TakeOrder(regularOrder) << "\n";
	std::cout << "Auto takes express? " << couriers[1]->TakeOrder(expressOrder) << "\n";

	try
	{
		couriers[0]->DeclineOrder(regularOrder->GetId());
	}
	catch (const CourierDeclineNotAllowedError& ex)
	{
		std::cout << "Rule check (decline): " << ex.what() << "\n";
	}

	auto declined = couriers[1]->DeclineOrder(expressOrder->GetId());
	std::cout << "Auto declined order #" << (declined ? declined->GetId() : -1) << "\n";

	try
	{
		couriers[0]->GoOffline();
	}
	catch (const CourierHasActiveOrdersError& ex)
	{
		std::cout << "Rule check (offline): " << ex.what() << "\n";
	}

	couriers[0]->CompleteOrder(regularOrder->GetId(), Cost{ 120, 0 });
	couriers[0]->GoOffline();
	std::cout << couriers[0]->GetName() << " earnings: " << couriers[0]->GetTotalEarnings()
		<< ", online=" << couriers[0]->IsOnline() << "\n";

	return 0;
}
