#include "BaseClient.hpp"
#include "BaseCourier.hpp"
#include "CityMap.hpp"
#include "CityTypes.hpp"
#include "FClient.hpp"
#include "FootBikeCourier.hpp"
#include "IDeclinable.hpp"
#include "IExpressCapable.hpp"
#include "MotoAutoCourier.hpp"
#include "UClient.hpp"
#include "rubles.hpp"
#include "zakaz.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main()
{
	std::cout << "=== COURIER SYSTEM: STEP 5 (INTERFACES & REFACTOR) ===\n\n";

	std::vector<std::unique_ptr<BaseClient>> clients;
	clients.push_back(std::make_unique<FClient>("Vlad", District::NorthWest, Point{ 1, 2 }));
	clients.push_back(std::make_unique<UClient>("Office NW", District::NorthWest, Point{ 3, 4 }));

	std::shared_ptr<Zakaz> expressOrder;
	for (const auto& client : clients)
	{
		if (auto* expressCapable = dynamic_cast<IExpressCapable*>(client.get()))
		{
			expressOrder = expressCapable->MakeExpressZakaz(12.0, "Urgent package");
			std::cout << "Express created: " << *expressOrder << "\n";
		}
		else
		{
			std::cout << client->GetName() << " cannot place express orders (no IExpressCapable)\n";
		}
	}

	auto clientCopy = clients[1]->Clone();
	std::cout << "Cloned client: " << *clientCopy << "\n\n";

	std::vector<std::unique_ptr<BaseCourier>> couriers;
	couriers.push_back(std::make_unique<FootBikeCourier>(
		"Alex", TransportType::Bicycle, District::NorthWest, Point{ 0, 0 }));
	couriers.push_back(std::make_unique<MotoAutoCourier>(
		"Max", TransportType::Auto, District::NorthWest, Point{ 1, 1 }));

	couriers[1]->TakeOrder(expressOrder);
	std::cout << "After assign: " << *expressOrder << "\n";

	for (const auto& courier : couriers)
	{
		if (auto* declinable = dynamic_cast<IDeclinable*>(courier.get()))
		{
			auto returned = declinable->DeclineOrder(expressOrder->GetId());
			std::cout << courier->GetName() << " declined -> " << *returned << "\n";
		}
		else
		{
			std::cout << courier->GetName() << " cannot decline (no IDeclinable)\n";
		}
	}

	const Cost sampleReward = Cost{ 30, 0 } * 4 * 1.2 * 1.4;
	std::cout << "\nSample Cost multiplication via CalcCost: " << sampleReward << "\n";

	return 0;
}
