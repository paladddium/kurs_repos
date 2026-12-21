#include "BaseClient.hpp"
#include "CityTypes.hpp"
#include "FClient.hpp"
#include "UClient.hpp"
#include "calc.hpp"
#include "error.hpp"
#include "kurier.hpp"
#include "manager.hpp"
#include "rubles.hpp"
#include "zakaz.hpp"

#include <iostream>
#include <memory>
#include <ranges>
#include <variant>
#include <vector>

template <typename... Handlers>
struct Overloaded : Handlers...
{
	using Handlers::operator()...;
};

int main()
{
	std::cout << "=== COURIER SYSTEM: STEP 2 (DISTRICTS & ORDERS) ===\n\n";

	auto individual = std::make_unique<FClient>("Vlad", District::NorthWest, Point{ 1, 2 });
	auto corporate = std::make_unique<UClient>("GmbH Random", District::SouthEast, Point{ 6, 7 });

	auto o1 = individual->MakeZakaz(6.5, false, "Lunch box");
	auto o2 = corporate->MakeZakaz(Point{ 5, 6 }, 18.0, true, "Office documents");

	std::cout << *individual << "\n";
	std::cout << *corporate << "\n";
	std::cout << *o1 << " | weightCoeff=" << o1->CalcWeightCoeff() << "\n";
	std::cout << *o2 << " | weightCoeff=" << o2->CalcWeightCoeff() << "\n\n";

	try
	{
		individual->MakeZakaz(3.0, true);
	}
	catch (const ExpressOrderNotAllowedError& ex)
	{
		std::cout << "Rule check: " << ex.what() << "\n";
	}

	try
	{
		individual->GoOffline();
	}
	catch (const ClientHasActiveOrdersError& ex)
	{
		std::cout << "Rule check: " << ex.what() << "\n";
	}

	o1->Close();
	individual->GoOffline();
	std::cout << individual->GetName() << " online: " << std::boolalpha << individual->IsOnline() << "\n\n";

	Manager<FClient> fManager("Individual Clients");
	fManager.Add(std::make_unique<FClient>("Anna", District::NorthEast, Point{ 6, 2 }));
	fManager.MassMakeZakaz(4.0, false);

	Manager<IMakeZakaz> allClients("All Active Clients");
	allClients.TakeAll(fManager);
	std::cout << "Managed active clients: " << allClients.Size() << "\n";

	Kurier bikeCourier("Alex", std::make_unique<AbilityBicycle>());
	std::cout << "Bike courier takes express 18kg? " << bikeCourier.TakeOrder(o2) << "\n";
	std::cout << "Bike courier takes closed 6.5kg? " << bikeCourier.TakeOrder(o1) << "\n";

	return 0;
}
