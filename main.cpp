#include "DeliverySystem.hpp"
#include "DispatchPolicies.hpp"
#include "FClient.hpp"
#include "FootBikeCourier.hpp"
#include "MotoAutoCourier.hpp"
#include "RewardPolicies.hpp"
#include "UClient.hpp"

#include <iostream>
#include <memory>

int main()
{
	std::cout << "=== COURIER SYSTEM: STEP 6 (POLICIES & DISPATCHER) ===\n\n";

	DeliverySystem system;

	// Сценарий А + Б: два курьера в NorthWest
	system.RegisterCourier(std::make_unique<FootBikeCourier>(
		"Alex", TransportType::Bicycle, District::NorthWest, Point{ 0, 0 }));
	system.RegisterCourier(std::make_unique<MotoAutoCourier>(
		"Max", TransportType::Auto, District::NorthWest, Point{ 1, 1 }));

	system.RegisterClient(std::make_unique<UClient>("Office NW", District::NorthWest, Point{ 3, 4 }));

	auto ord1 = system.PlaceOrder("Office NW", 8.0, false, "Lunch boxes");
	system.CourierDeclineOrder("Max", ord1->GetId()); // Max отказывается -> уходит к Alex!
	system.CompleteOrder("Alex", ord1->GetId());

	// Сценарий В: все курьеры выходят, копятся заказы -> заходит один курьер с повышенным спросом
	system.SetCourierOnline("Alex", false);
	system.SetCourierOnline("Max", false);

	auto ord2 = system.PlaceOrder("Office NW", Point{ 4, 4 }, 12.0, false, "Monitors");
	auto ord3 = system.PlaceOrder("Office NW", Point{ 2, 3 }, 6.0, false, "Printers");

	system.SetRewardPolicy(std::make_unique<ExpressBonusRewardPolicy>(Cost{ 100, 0 }));
	system.SetDispatchPolicy(std::make_unique<NearestCourierDispatchPolicy>());

	system.SetCourierOnline("Alex", true); // Alex заходит -> получает ord2 и ord3 с коэффициентом спроса!
	system.CompleteOrder("Alex", ord2->GetId());
	system.CompleteOrder("Alex", ord3->GetId());

	system.PrintSummary();
	return 0;
}
