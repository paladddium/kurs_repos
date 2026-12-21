#include "BaseClient.hpp"
#include "FClient.hpp"
#include "UClient.hpp"
#include "calc.hpp"
#include "error.hpp"
#include "kurier.hpp"
#include "manager.hpp"
#include "rubles.hpp"
#include "zakaz.hpp"

#include <algorithm>
#include <iostream>
#include <map>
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
	std::cout << "=== COURIER SYSTEM: CLEAN CORE ===\n\n";

	// 1. Клиенты: лимиты (2 vs 4) и ускоренная доставка только для юр. лиц
	auto individual = std::make_unique<FClient>("Vlad");
	auto corporate = std::make_unique<UClient>("GmbH Random");

	auto o1 = individual->MakeZakaz(5);
	auto o2 = corporate->MakeZakaz(25, true);

	std::cout << *individual << "\n";
	std::cout << *corporate << "\n";

	try
	{
		individual->MakeZakaz(3, true); // физ. лицу нельзя express
	}
	catch (const std::exception& ex)
	{
		std::cout << "Expected rule check: " << ex.what() << "\n";
	}

	try
	{
		individual->GoOffline(); // нельзя выйти с активным заказом
	}
	catch (const ClientHasActiveOrdersError& ex)
	{
		std::cout << "Expected rule check: " << ex.what() << "\n";
	}

	o1->Close();
	individual->GoOffline();
	std::cout << individual->GetName() << " online: " << std::boolalpha << individual->IsOnline() << "\n\n";

	// 2. Шаблонный Manager<T> + std::span + CalcCost
	Manager<FClient> fManager("Individual Clients");
	fManager.Add(std::make_unique<FClient>("Anna"));
	fManager.MassMakeZakaz(4, false);

	Manager<IMakeZakaz> allClients("All Active Clients");
	allClients.TakeAll(fManager);
	std::cout << "Managed active clients: " << allClients.Size() << "\n";
	std::cout << "Sum of tariffs: " << CalcTotalCost(BASE_TARIFFS) << "\n";
	std::cout << "Weighted cost (CalcCost): " << CalcCost(300, 1.5) << "\n\n";

	// 3. Курьер + std::function + std::weak_ptr
	Kurier bikeCourier("Alex", std::make_unique<AbilityBicycle>());
	std::cout << "Bike courier takes express 25kg? " << bikeCourier.TakeOrder(o2) << "\n";

	bikeCourier.SetAbilityPolicy([](const Zakaz& z) { return z.GetWeight() <= 30; });
	std::cout << "After policy update, takes 25kg? " << bikeCourier.TakeOrder(o2) << "\n";
	bikeCourier.PrintOrders();

	// 4. STL + std::views + std::variant
	std::vector<std::shared_ptr<Zakaz>> orders{ o1, o2 };
	auto activeSpecialIds = orders
		| std::views::filter([](const auto& z) { return z->IsActive() && z->IsSpecial(); })
		| std::views::transform([](const auto& z) { return z->GetId(); });

	std::cout << "\nActive special order IDs: ";
	for (int id : activeSpecialIds)
	{
		std::cout << "#" << id << " ";
	}
	std::cout << "\n";

	std::vector<PaymentMethod> payments{
		CashPayment{ Cost{ 300, 0 } },
		CorporateBill{ "GmbH Random", "INV-2026-09" }
	};
	for (const auto& p : payments)
	{
		std::visit(Overloaded{
			[](const CashPayment& c) { std::cout << "Cash: " << c.amount << "\n"; },
			[](const CardPayment& c) { std::cout << "Card (*" << c.cardMask << "): " << c.amount << "\n"; },
			[](const CorporateBill& b) { std::cout << "Invoice #" << b.invoiceNumber << "\n"; }
		}, p);
	}

	return 0;
}
