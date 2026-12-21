#include "EventGenerator.hpp"
#include "BaseCourier.hpp"
#include "CityTypes.hpp"
#include "DeliverySystem.hpp"
#include "DispatchPolicies.hpp"
#include "FClient.hpp"
#include "FootBikeCourier.hpp"
#include "IExpressCapable.hpp"
#include "MotoAutoCourier.hpp"
#include "RewardPolicies.hpp"
#include "UClient.hpp"
#include "rubles.hpp"

#include <fstream>
#include <iostream>
#include <memory>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <variant>

namespace
{
	template <typename... Handlers>
	struct Overloaded : Handlers...
	{
		using Handlers::operator()...;
	};

	District ParseDistrict(std::string_view token)
	{
		if (token == "NorthWest" || token == "NW") return District::NorthWest;
		if (token == "NorthEast" || token == "NE") return District::NorthEast;
		if (token == "SouthWest" || token == "SW") return District::SouthWest;
		if (token == "SouthEast" || token == "SE") return District::SouthEast;
		throw std::invalid_argument{ "Unknown district: " + std::string(token) };
	}

	TransportType ParseTransport(std::string_view token)
	{
		if (token == "Foot") return TransportType::Foot;
		if (token == "Bicycle") return TransportType::Bicycle;
		if (token == "Moto") return TransportType::Moto;
		if (token == "Auto") return TransportType::Auto;
		throw std::invalid_argument{ "Unknown transport: " + std::string(token) };
	}
}

EventGenerator::EventGenerator()
	: m_rng{ std::random_device{}() }
{}

EventGenerator::EventGenerator(unsigned int seed)
	: m_rng{ seed }
{}

double EventGenerator::GenerateRandomWeight()
{
	std::uniform_int_distribution<int> dist{ 2, 50 }; // 1.0 .. 25.0 kg with 0.5 step
	return static_cast<double>(dist(m_rng)) * 0.5;
}

bool EventGenerator::GenerateRandomSpecial()
{
	std::bernoulli_distribution dist{ 0.35 };
	return dist(m_rng);
}

int EventGenerator::ResolveOrderId(const std::string& token) const
{
	if (token == "LAST")
	{
		if (m_lastOrderId <= 0)
		{
			throw std::runtime_error{ "No orders have been created yet" };
		}
		return m_lastOrderId;
	}
	return std::stoi(token);
}

bool EventGenerator::RunFile(const std::string& filePath, DeliverySystem& system)
{
	std::ifstream in{ filePath };
	if (!in.is_open())
	{
		return false;
	}

	std::vector<std::string> lines;
	std::string line;
	while (std::getline(in, line))
	{
		lines.push_back(line);
	}

	RunLines(lines, system);
	return true;
}

void EventGenerator::RunLines(const std::vector<std::string>& lines, DeliverySystem& system)
{
	for (const std::string& line : lines)
	{
		ProcessLine(line, system);
	}
}

void EventGenerator::ProcessLine(const std::string& line, DeliverySystem& system)
{
	std::istringstream iss{ line };
	std::string cmd;
	if (!(iss >> cmd) || cmd.empty() || cmd[0] == '#' || cmd.starts_with("//"))
	{
		return;
	}

	try
	{
		if (cmd == "REGISTER_FCLIENT")
		{
			std::string name, districtStr;
			int x{}, y{};
			if (!(iss >> name >> districtStr >> x >> y))
			{
				throw std::invalid_argument{ "Usage: REGISTER_FCLIENT <name> <district> <x> <y>" };
			}
			system.RegisterClient(std::make_unique<FClient>(name, ParseDistrict(districtStr), Point{ x, y }));
		}
		else if (cmd == "REGISTER_UCLIENT")
		{
			std::string name, districtStr;
			int x{}, y{};
			if (!(iss >> name >> districtStr >> x >> y))
			{
				throw std::invalid_argument{ "Usage: REGISTER_UCLIENT <name> <district> <x> <y>" };
			}
			system.RegisterClient(std::make_unique<UClient>(name, ParseDistrict(districtStr), Point{ x, y }));
		}
		else if (cmd == "REGISTER_COURIER")
		{
			std::string transportStr, name, districtStr;
			int x{}, y{};
			if (!(iss >> transportStr >> name >> districtStr >> x >> y))
			{
				throw std::invalid_argument{ "Usage: REGISTER_COURIER <Foot|Bicycle|Moto|Auto> <name> <district> <x> <y>" };
			}
			const TransportType t = ParseTransport(transportStr);
			const District d = ParseDistrict(districtStr);
			if (t == TransportType::Foot || t == TransportType::Bicycle)
			{
				system.RegisterCourier(std::make_unique<FootBikeCourier>(name, t, d, Point{ x, y }));
			}
			else
			{
				system.RegisterCourier(std::make_unique<MotoAutoCourier>(name, t, d, Point{ x, y }));
			}
		}
		else if (cmd == "CLIENT_ONLINE" || cmd == "CLIENT_OFFLINE")
		{
			std::string name;
			if (!(iss >> name))
			{
				throw std::invalid_argument{ "Client name expected" };
			}
			system.SetClientOnline(name, cmd == "CLIENT_ONLINE");
		}
		else if (cmd == "COURIER_ONLINE" || cmd == "COURIER_OFFLINE")
		{
			std::string name;
			if (!(iss >> name))
			{
				throw std::invalid_argument{ "Courier name expected" };
			}
			system.SetCourierOnline(name, cmd == "COURIER_ONLINE");
		}
		else if (cmd == "ROAD_CLOSE" || cmd == "ROAD_OPEN")
		{
			int x1{}, y1{}, x2{}, y2{};
			if (!(iss >> x1 >> y1 >> x2 >> y2))
			{
				throw std::invalid_argument{ "Usage: ROAD_CLOSE/OPEN <x1> <y1> <x2> <y2>" };
			}
			system.SetRoadStatus(Point{ x1, y1 }, Point{ x2, y2 }, cmd == "ROAD_OPEN");
		}
		else if (cmd == "ORDER" || cmd == "ORDER_AT")
		{
			std::string clientName, weightTok, specTok;
			int customX{}, customY{};
			const bool hasCustomAddress = (cmd == "ORDER_AT");

			if (!(iss >> clientName))
			{
				throw std::invalid_argument{ "Client name expected" };
			}
			if (hasCustomAddress && !(iss >> customX >> customY))
			{
				throw std::invalid_argument{ "Coordinates expected for ORDER_AT" };
			}
			if (!(iss >> weightTok >> specTok))
			{
				throw std::invalid_argument{ "Weight and special flag expected" };
			}

			std::string composition;
			std::getline(iss >> std::ws, composition);
			if (composition.empty())
			{
				composition = "Generated order";
			}

			const double weight = (weightTok == "RANDOM")
				? GenerateRandomWeight()
				: std::stod(weightTok);

			bool isSpecial = false;
			if (specTok == "RANDOM")
			{
				const BaseClient* client = system.GetClients().Find(clientName);
				const bool canExpress = (dynamic_cast<const IExpressCapable*>(client) != nullptr);
				isSpecial = canExpress ? GenerateRandomSpecial() : false;
			}
			else
			{
				isSpecial = (specTok == "1" || specTok == "true");
			}

			auto order = hasCustomAddress
				? system.PlaceOrder(clientName, Point{ customX, customY }, weight, isSpecial, composition)
				: system.PlaceOrder(clientName, weight, isSpecial, composition);
			m_lastOrderId = order->GetId();
		}
		else if (cmd == "DECLINE")
		{
			std::string courierName, idTok;
			if (!(iss >> courierName >> idTok))
			{
				throw std::invalid_argument{ "Usage: DECLINE <courierName> <orderId|LAST>" };
			}
			system.CourierDeclineOrder(courierName, ResolveOrderId(idTok));
		}
		else if (cmd == "COMPLETE")
		{
			std::string courierName, idTok;
			if (!(iss >> courierName >> idTok))
			{
				throw std::invalid_argument{ "Usage: COMPLETE <courierName> <orderId|LAST>" };
			}
			system.CompleteOrder(courierName, ResolveOrderId(idTok));
		}
		else if (cmd == "SET_REWARD")
		{
			std::string mode;
			iss >> mode;
			if (mode == "express")
			{
				system.SetRewardPolicy(std::make_unique<ExpressBonusRewardPolicy>(Cost{ 100, 0 }));
			}
			else
			{
				system.SetRewardPolicy(std::make_unique<StandardRewardPolicy>());
			}
			std::cout << "[CONFIG] Reward policy switched to: " << mode << "\n";
		}
		else if (cmd == "SET_DISPATCH")
		{
			std::string mode;
			iss >> mode;
			if (mode == "nearest")
			{
				system.SetDispatchPolicy(std::make_unique<NearestCourierDispatchPolicy>());
			}
			else
			{
				system.SetDispatchPolicy(std::make_unique<TransportPriorityDispatchPolicy>());
			}
			std::cout << "[CONFIG] Dispatch policy switched to: " << mode << "\n";
		}
		else if (cmd == "SUMMARY")
		{
			system.PrintSummary();
		}
		else
		{
			std::cout << "[WARN] Unknown command: " << cmd << "\n";
		}
	}
	catch (const std::exception& ex)
	{
		std::cout << "[RULE/ERROR] " << ex.what() << " (line: \"" << line << "\")\n";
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
