#include "EventGenerator.hpp"
#include "BaseClient.hpp"
#include "BaseCourier.hpp"
#include "CityMap.hpp"
#include "CityTypes.hpp"
#include "DeliverySystem.hpp"
#include "DispatchPolicies.hpp"
#include "FClient.hpp"
#include "FootBikeCourier.hpp"
#include "IDeclinable.hpp"
#include "MotoAutoCourier.hpp"
#include "RewardPolicies.hpp"
#include "UClient.hpp"
#include "rubles.hpp"

#include <array>
#include <fstream>
#include <iostream>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <variant>
#include <vector>

namespace
{
	template <typename... Handlers>
	struct Overloaded : Handlers...
	{
		using Handlers::operator()...;
	};

	std::string Trim(std::string_view sv)
	{
		const auto first = sv.find_first_not_of(" \t\r\n");
		if (first == std::string_view::npos)
		{
			return {};
		}
		const auto last = sv.find_last_not_of(" \t\r\n");
		return std::string(sv.substr(first, last - first + 1));
	}

	constexpr std::array<District, 4> ALL_DISTRICTS{
		District::NorthWest,
		District::NorthEast,
		District::SouthWest,
		District::SouthEast
	};

	constexpr std::array<TransportType, 4> ALL_TRANSPORTS{
		TransportType::Foot,
		TransportType::Bicycle,
		TransportType::Moto,
		TransportType::Auto
	};

	constexpr std::array<std::string_view, 5> ORDER_COMPOSITIONS{
		"Lunch box",
		"Groceries",
		"Documents",
		"Electronics",
		"Office parcel"
	};
}

EventGenerator::EventGenerator(GeneratorConfig config)
	: m_config{ std::move(config) }
	, m_rng{ m_config.seed == 0 ? std::random_device{}() : m_config.seed }
{}

GeneratorConfig EventGenerator::LoadConfig(const std::string& filePath, bool& loaded)
{
	GeneratorConfig cfg;
	std::ifstream in{ filePath };
	if (!in.is_open())
	{
		loaded = false;
		return cfg;
	}

	loaded = true;
	std::string line;
	while (std::getline(in, line))
	{
		const std::string clean = Trim(line);
		if (clean.empty() || clean[0] == '#')
		{
			continue;
		}
		const auto eqPos = clean.find('=');
		if (eqPos == std::string::npos)
		{
			continue;
		}
		const std::string key = Trim(std::string_view{ clean }.substr(0, eqPos));
		const std::string val = Trim(std::string_view{ clean }.substr(eqPos + 1));

		try
		{
			if (key == "steps") cfg.steps = std::stoi(val);
			else if (key == "initial_clients") cfg.initialClients = std::stoi(val);
			else if (key == "initial_couriers") cfg.initialCouriers = std::stoi(val);
			else if (key == "seed") cfg.seed = static_cast<unsigned int>(std::stoul(val));
			else if (key == "weight_client") cfg.weightClient = std::stoi(val);
			else if (key == "weight_courier") cfg.weightCourier = std::stoi(val);
			else if (key == "weight_order") cfg.weightOrder = std::stoi(val);
			else if (key == "weight_delivery") cfg.weightDelivery = std::stoi(val);
			else if (key == "weight_road") cfg.weightRoad = std::stoi(val);
			else if (key == "express_chance") cfg.expressChance = std::stod(val);
			else if (key == "decline_chance") cfg.declineChance = std::stod(val);
			else if (key == "reward_policy") cfg.rewardPolicy = val;
			else if (key == "dispatch_policy") cfg.dispatchPolicy = val;
		}
		catch (const std::exception& ex)
		{
			std::cout << "[CONFIG WARN] Invalid value for '" << key << "': " << ex.what() << "\n";
		}
	}

	return cfg;
}

int EventGenerator::RandomInt(int minVal, int maxVal)
{
	std::uniform_int_distribution<int> dist{ minVal, maxVal };
	return dist(m_rng);
}

double EventGenerator::RandomWeight()
{
	// 1.0 .. 25.0 kg with 0.5 step
	return static_cast<double>(RandomInt(2, 50)) * 0.5;
}

void EventGenerator::SpawnRandomClient(DeliverySystem& system)
{
	const District district = ALL_DISTRICTS[static_cast<std::size_t>(RandomInt(0, 3))];
	const auto bounds = GetDistrictBounds(district);
	const Point pos{ RandomInt(bounds.minX, bounds.maxX), RandomInt(bounds.minY, bounds.maxY) };
	const std::string name = "Client_" + std::to_string(++m_clientCounter);

	std::bernoulli_distribution isCorporate{ 0.45 };
	if (isCorporate(m_rng))
	{
		system.RegisterClient(std::make_unique<UClient>(name, district, pos));
	}
	else
	{
		system.RegisterClient(std::make_unique<FClient>(name, district, pos));
	}
}

void EventGenerator::SpawnRandomCourier(DeliverySystem& system)
{
	const District district = ALL_DISTRICTS[static_cast<std::size_t>(RandomInt(0, 3))];
	const auto bounds = GetDistrictBounds(district);
	const Point pos{ RandomInt(bounds.minX, bounds.maxX), RandomInt(bounds.minY, bounds.maxY) };
	const TransportType transport = ALL_TRANSPORTS[static_cast<std::size_t>(RandomInt(0, 3))];
	const std::string name = "Courier_" + std::to_string(++m_courierCounter);

	if (transport == TransportType::Foot || transport == TransportType::Bicycle)
	{
		system.RegisterCourier(std::make_unique<FootBikeCourier>(name, transport, district, pos));
	}
	else
	{
		system.RegisterCourier(std::make_unique<MotoAutoCourier>(name, transport, district, pos));
	}
}

void EventGenerator::TriggerClientEvent(DeliverySystem& system)
{
	const auto& clients = system.GetClients().Items();
	std::bernoulli_distribution createNew{ 0.30 };
	if (clients.empty() || createNew(m_rng))
	{
		SpawnRandomClient(system);
		return;
	}

	const std::size_t idx = static_cast<std::size_t>(RandomInt(0, static_cast<int>(clients.size()) - 1));
	const BaseClient* client = clients[idx].get();
	system.SetClientOnline(client->GetName(), !client->IsOnline());
}

void EventGenerator::TriggerCourierEvent(DeliverySystem& system)
{
	const auto& couriers = system.GetCouriers().Items();
	std::bernoulli_distribution createNew{ 0.30 };
	if (couriers.empty() || createNew(m_rng))
	{
		SpawnRandomCourier(system);
		return;
	}

	const std::size_t idx = static_cast<std::size_t>(RandomInt(0, static_cast<int>(couriers.size()) - 1));
	const BaseCourier* courier = couriers[idx].get();
	system.SetCourierOnline(courier->GetName(), !courier->IsOnline());
}

void EventGenerator::TriggerOrderEvent(DeliverySystem& system)
{
	std::vector<const BaseClient*> onlineClients;
	for (const auto& client : system.GetClients().Items())
	{
		if (client && client->IsOnline())
		{
			onlineClients.push_back(client.get());
		}
	}

	if (onlineClients.empty())
	{
		SpawnRandomClient(system);
		return;
	}

	const BaseClient* client = onlineClients[static_cast<std::size_t>(
		RandomInt(0, static_cast<int>(onlineClients.size()) - 1))];
	const auto bounds = GetDistrictBounds(client->GetDistrict());
	const Point addr{ RandomInt(bounds.minX, bounds.maxX), RandomInt(bounds.minY, bounds.maxY) };
	const double weight = RandomWeight();
	const std::string_view comp = ORDER_COMPOSITIONS[static_cast<std::size_t>(
		RandomInt(0, static_cast<int>(ORDER_COMPOSITIONS.size()) - 1))];

	std::bernoulli_distribution expressDist{ m_config.expressChance };
	const bool isSpecial = expressDist(m_rng);

	system.PlaceOrder(client->GetName(), addr, weight, isSpecial, comp);
}

void EventGenerator::TriggerDeliveryEvent(DeliverySystem& system)
{
	std::vector<const BaseCourier*> busyCouriers;
	for (const auto& courier : system.GetCouriers().Items())
	{
		if (courier && courier->GetActiveOrderCount() > 0)
		{
			busyCouriers.push_back(courier.get());
		}
	}

	if (busyCouriers.empty())
	{
		TriggerOrderEvent(system);
		return;
	}

	const BaseCourier* courier = busyCouriers[static_cast<std::size_t>(
		RandomInt(0, static_cast<int>(busyCouriers.size()) - 1))];
	const auto ids = courier->GetActiveOrderIds();
	if (ids.empty())
	{
		return;
	}
	const int orderId = ids[static_cast<std::size_t>(RandomInt(0, static_cast<int>(ids.size()) - 1))];

	const bool canDecline = (dynamic_cast<const IDeclinable*>(courier) != nullptr);
	std::bernoulli_distribution declineDist{ m_config.declineChance };

	if (canDecline && declineDist(m_rng))
	{
		system.CourierDeclineOrder(courier->GetName(), orderId);
	}
	else
	{
		system.CompleteOrder(courier->GetName(), orderId);
	}
}

void EventGenerator::TriggerRoadEvent(DeliverySystem& system)
{
	std::bernoulli_distribution horizontalDist{ 0.5 };
	const bool isHorizontal = horizontalDist(m_rng);

	Point a{};
	Point b{};
	if (isHorizontal)
	{
		a = { RandomInt(0, CityMap::BLOCKS_PER_SIDE - 1), RandomInt(0, CityMap::GRID_SIZE - 1) };
		b = { a.x + 1, a.y };
	}
	else
	{
		a = { RandomInt(0, CityMap::GRID_SIZE - 1), RandomInt(0, CityMap::BLOCKS_PER_SIDE - 1) };
		b = { a.x, a.y + 1 };
	}

	const bool currentlyOpen = system.GetMap().IsRoadOpen(a, b);
	system.SetRoadStatus(a, b, !currentlyOpen);
}

void EventGenerator::RunSimulation(DeliverySystem& system)
{
	if (m_config.rewardPolicy == "express")
	{
		system.SetRewardPolicy(std::make_unique<ExpressBonusRewardPolicy>(Cost{ 100, 0 }));
	}
	else
	{
		system.SetRewardPolicy(std::make_unique<StandardRewardPolicy>());
	}

	if (m_config.dispatchPolicy == "nearest")
	{
		system.SetDispatchPolicy(std::make_unique<NearestCourierDispatchPolicy>());
	}
	else
	{
		system.SetDispatchPolicy(std::make_unique<TransportPriorityDispatchPolicy>());
	}

	std::cout << "--- INITIALIZING SIMULATION ---\n";
	for (int i = 0; i < m_config.initialClients; ++i)
	{
		SpawnRandomClient(system);
	}
	for (int i = 0; i < m_config.initialCouriers; ++i)
	{
		SpawnRandomCourier(system);
	}

	std::discrete_distribution<int> eventDist{
		static_cast<double>(std::max(0, m_config.weightClient)),
		static_cast<double>(std::max(0, m_config.weightCourier)),
		static_cast<double>(std::max(0, m_config.weightOrder)),
		static_cast<double>(std::max(0, m_config.weightDelivery)),
		static_cast<double>(std::max(0, m_config.weightRoad))
	};

	std::cout << "\n--- RUNNING " << m_config.steps << " RANDOM EVENTS ---\n";
	for (int step = 1; step <= m_config.steps; ++step)
	{
		std::cout << "\n[Step " << step << "] ";
		const int eventType = eventDist(m_rng);
		try
		{
			switch (eventType)
			{
			case 0: TriggerClientEvent(system); break;
			case 1: TriggerCourierEvent(system); break;
			case 2: TriggerOrderEvent(system); break;
			case 3: TriggerDeliveryEvent(system); break;
			case 4: TriggerRoadEvent(system); break;
			default: break;
			}
		}
		catch (const std::exception& ex)
		{
			std::cout << "[RULE BLOCKED] " << ex.what() << "\n";
		}
	}
}

void EventGenerator::PrintObserverReport(const DeliverySystem& system)
{
	std::cout << "\n=== OBSERVER ANALYTICS REPORT ===\n";

	const auto& orders = system.GetAllOrders();
	auto completedView = orders
		| std::views::filter([](const auto& o) { return o && !o->IsActive(); });

	std::vector<Cost> completedRewards;
	std::cout << "Completed orders & payments:\n";
	for (const auto& order : completedView)
	{
		completedRewards.push_back(order->GetReward());
		std::cout << "  #" << order->GetId() << " (" << order->GetComposition()
			<< ", reward=" << order->GetReward() << ") -> ";

		std::visit(Overloaded{
			[](const CashPayment& c) {
				std::cout << "Paid by Cash: " << c.amount << "\n";
			},
			[](const CardPayment& c) {
				std::cout << "Paid by Card (*" << c.cardMask << "): " << c.amount << "\n";
			},
			[](const CorporateBill& b) {
				std::cout << "Corporate invoice #" << b.invoiceNumber
					<< " (" << b.companyName << ")\n";
			}
		}, order->GetPaymentMethod());
	}

	std::cout << "Total courier payouts (std::span): "
		<< CalcTotalCost(std::span<const Cost>{ completedRewards }) << "\n";

	auto activeIds = orders
		| std::views::filter([](const auto& o) { return o && o->IsActive(); })
		| std::views::transform([](const auto& o) { return o->GetId(); });

	std::cout << "Still active order IDs (std::views): ";
	bool anyActive = false;
	for (int id : activeIds)
	{
		std::cout << "#" << id << " ";
		anyActive = true;
	}
	if (!anyActive)
	{
		std::cout << "none";
	}
	std::cout << "\n=================================\n";
}
