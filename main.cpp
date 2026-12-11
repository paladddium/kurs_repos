#include "client.hpp"
#include "zakaz.hpp"
#include "kurier.hpp"
#include "error.hpp"
#include "rubles.hpp"
#include "calc.hpp"
#include "manager.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <list>
#include <map>
#include <algorithm>
#include <ranges>
#include <iterator>
#include <variant>

using namespace std;

template <typename... Handlers>
struct Overloaded : Handlers...
{
	using Handlers::operator()...;
};

int main()
{
	cout << "=== LAB 07: STL CONTAINERS, ALGORITHMS & LAMBDAS ===\n\n";

	// ---------------------------------------------------------
	// 7. Обобщённая лямбда (C++20) для вывода любых контейнеров
	// ---------------------------------------------------------
	auto printContainer = [](string_view title, const auto& container) {
		cout << title << ": ";
		for (const auto& item : container)
		{
			cout << item << " | ";
		}
		cout << "\n";
		};

	// ---------------------------------------------------------
	// 1. КОНТЕЙНЕРЫ (array, vector, list, map, span)
	// ---------------------------------------------------------
	cout << "--- 1. Containers ---\n";

	// std::array + std::span
	printContainer("Base tariffs (std::array)", BASE_TARIFFS);
	cout << "Sum of all tariffs (std::span): " << CalcTotalCost(BASE_TARIFFS) << "\n";
	cout << "Sum of first 2 tariffs (std::span subview): "
		<< CalcTotalCost(std::span{ BASE_TARIFFS }.first(2)) << "\n\n";

	// Полиморфный std::vector<std::unique_ptr<BaseClient>>
	vector<unique_ptr<BaseClient>> clients;
	clients.push_back(make_unique<FClient>("Vlad"));
	clients.push_back(make_unique<UClient>("GmbH Random"));
	clients.push_back(make_unique<GuestClient>("Anonymous"));
	clients.push_back(make_unique<FClient>("Anna"));

	cout << "\nPolymorphic clients in std::vector:\n";
	for (const auto& cl : clients)
	{
		cout << "  " << cl->GetName() << " -> " << *cl;
	}

	// Работа Manager из ЛР 6 (внутри тоже std::vector<std::unique_ptr<T>>)
	Manager<FClient> FManager("FClients");
	FManager.Add(make_unique<FClient>("Kolya"));
	FManager.MassMakeZakaz(false);

	Manager<UClient> UManager("UClients");
	UManager.Add(make_unique<UClient>("Farben GmbH"));

	Manager<IMakeZakaz> UniversalManager("All Active Clients");
	UniversalManager.TakeAll(FManager);
	UniversalManager.TakeAll(UManager);
	cout << "Total in UniversalManager: " << UniversalManager.Size() << "\n";

	// std::list: очередь заказов в диспетчерской (частое удаление из середины)
	list<shared_ptr<Zakaz>> dispatchQueue;
	auto z1 = make_shared<Zakaz>(); z1->FormZakaz(false, 5);
	auto z2 = make_shared<Zakaz>(); z2->FormZakaz(true, 25);
	auto z3 = make_shared<Zakaz>(); z3->FormZakaz(false, 2);
	auto z4 = make_shared<Zakaz>(); z4->FormZakaz(true, 15);
	dispatchQueue.push_back(z1);
	dispatchQueue.push_back(z2);
	dispatchQueue.push_back(z3);
	dispatchQueue.push_back(z4);

	// std::map: баланс/долг клиентов по имени (сортировка по ключу)
	map<string, Cost> clientDebts{
		{ "Vlad", Cost{ 300, 0 } },
		{ "GmbH Random", Cost{ 1200, 50 } }
	};
	clientDebts["Anna"] += Cost{ 600, 0 };

	cout << "\nClient debts (std::map, sorted by name):\n";
	for (const auto& [name, debt] : clientDebts)
	{
		cout << "  " << name << ": " << debt << "\n";
	}

	// ---------------------------------------------------------
	// 2 & 4. АЛГОРИТМЫ И ЛЯМБДА-ФУНКЦИИ
	// ---------------------------------------------------------
	cout << "\n--- 2 & 4. Algorithms & Lambdas ---\n";

	vector<shared_ptr<Zakaz>> orders(dispatchQueue.begin(), dispatchQueue.end());

	// std::sort (по весу заказа)
	ranges::sort(orders, [](const auto& a, const auto& b) {
		return a->GetWeight() < b->GetWeight();
		});
	cout << "Sorted orders by weight:\n";
	for (const auto& z : orders) cout << "  " << *z << "\n";

	// std::min_element и std::max_element
	auto byWeight = [](const auto& a, const auto& b) {
		return a->GetWeight() < b->GetWeight();
		};
	auto lightest = ranges::min_element(orders, byWeight);
	auto heaviest = ranges::max_element(orders, byWeight);
	cout << "Lightest: " << **lightest << "\n";
	cout << "Heaviest: " << **heaviest << "\n";

	// std::find (в std::list) и std::find_if (в std::vector)
	auto foundInList = ranges::find(dispatchQueue, z3);
	if (foundInList != dispatchQueue.end())
	{
		cout << "Found in std::list via std::find: " << **foundInList << "\n";
		dispatchQueue.erase(foundInList);
	}

	auto firstHeavy = ranges::find_if(orders, [](const auto& z) {
		return z->GetWeight() > 10;
		});
	if (firstHeavy != orders.end())
	{
		cout << "First order > 10kg (find_if): " << **firstHeavy << "\n";
	}

	// std::any_of
	bool hasSpecial = ranges::any_of(orders, [](const auto& z) {
		return z->IsSpecial();
		});
	cout << "Any special orders? " << boolalpha << hasSpecial << "\n";

	// std::copy и std::copy_if
	vector<shared_ptr<Zakaz>> archiveCopy;
	ranges::copy(orders, back_inserter(archiveCopy));

	vector<shared_ptr<Zakaz>> specialOrders;
	ranges::copy_if(orders, back_inserter(specialOrders), [](const auto& z) {
		return z->IsSpecial();
		});
	cout << "Copied special orders count (copy_if): " << specialOrders.size() << "\n";

	// std::transform (расчёт стоимости каждого заказа)
	vector<Cost> orderCosts;
	ranges::transform(orders, back_inserter(orderCosts), [](const auto& z) {
		if (z->GetWeight() > 20) return GetTariff(TariffType::eHeavy);
		if (z->IsSpecial()) return GetTariff(TariffType::eExpress);
		return GetTariff(TariffType::eStandard);
		});
	printContainer("Calculated costs (transform)", orderCosts);

	// std::views::filter и std::views::transform
	auto heavySpecialIds = orders
		| views::filter([](const auto& z) { return z->IsSpecial() && z->GetWeight() >= 15; })
		| views::transform([](const auto& z) { return z->getID(); });
	printContainer("IDs of heavy special orders (views)", heavySpecialIds);

	// std::remove_if + erase
	auto removedRange = ranges::remove_if(orders, [](const auto& z) {
		return z->GetWeight() < 5;
		});
	orders.erase(removedRange.begin(), removedRange.end());
	cout << "Orders remaining after remove_if + erase (weight >= 5kg): " << orders.size() << "\n";

	// ---------------------------------------------------------
	// 5. ЗАХВАТ ПЕРЕМЕННЫХ (по значению vs по ссылке + [this])
	// ---------------------------------------------------------
	cout << "\n--- 5. Variable Capture ---\n";

	int weightThreshold = 10;
	auto countByValue = [weightThreshold](const auto& z) {
		return z->GetWeight() > weightThreshold;
		};
	auto countByRef = [&weightThreshold](const auto& z) {
		return z->GetWeight() > weightThreshold;
		};

	weightThreshold = 20;

	cout << "Threshold changed 10 -> 20 after lambda creation:\n";
	cout << "  Captured by value [weightThreshold] (checks > 10): "
		<< ranges::count_if(archiveCopy, countByValue) << "\n";
	cout << "  Captured by ref [&weightThreshold]   (checks > 20): "
		<< ranges::count_if(archiveCopy, countByRef) << "\n";

	// Захват [this] внутри BaseClient::ZList()
	auto clientWithOrders = make_unique<FClient>("Dmitry");
	clientWithOrders->MakeZakaz(true);
	clientWithOrders->ZList();

	// ---------------------------------------------------------
	// 3. std::variant + std::visit
	// ---------------------------------------------------------
	cout << "\n--- 3. std::variant & std::visit ---\n";

	vector<PaymentMethod> payments{
		CashPayment{ Cost{ 300, 0 } },
		CardPayment{ Cost{ 600, 0 }, "8841" },
		CorporateBill{ "GmbH Random", "INV-2026-09" }
	};

	for (const auto& p : payments)
	{
		visit(Overloaded{
			[](const CashPayment& cash) {
				cout << "  Paid by Cash: " << cash.amount << "\n";
			},
			[](const CardPayment& card) {
				cout << "  Paid by Card (*" << card.cardMask << "): " << card.amount << "\n";
			},
			[](const CorporateBill& bill) {
				cout << "  Corporate invoice #" << bill.invoiceNumber
					 << " for " << bill.companyName << "\n";
			}
			}, p);
	}

	// ---------------------------------------------------------
	// 6. std::function в поле (смена поведения лямбдой)
	// ---------------------------------------------------------
	cout << "\n--- 6. std::function in field ---\n";

	Kurier bikeCourier("Alex", make_unique<AbilityBicycle>(), [](const Zakaz& z) {
		return z.GetWeight() <= 5;
		});

	bikeCourier.CheckAbility(*z1); // 5 кг -> ABLE
	bikeCourier.CheckAbility(*z2); // 25 кг -> NOT ABLE

	cout << "Updating courier policy via lambda...\n";
	bikeCourier.SetAbilityPolicy([](const Zakaz& z) {
		return z.GetWeight() <= 30;
		});

	bikeCourier.CheckAbility(*z2); // 25 кг -> теперь ABLE!

	cout << "\n=== END OF PROGRAM ===\n";
	return 0;
}
