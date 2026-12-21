#include "DeliverySystem.hpp"
#include "DispatchPolicies.hpp"
#include "IDeclinable.hpp"
#include "IExpressCapable.hpp"
#include "IMakeZakaz.hpp"
#include "RewardPolicies.hpp"
#include "error.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

DeliverySystem::DeliverySystem(
	std::unique_ptr<IRewardPolicy> rewardPolicy,
	std::unique_ptr<IDispatchPolicy> dispatchPolicy)
	: m_rewardPolicy{ rewardPolicy ? std::move(rewardPolicy) : std::make_unique<StandardRewardPolicy>() }
	, m_dispatchPolicy{ dispatchPolicy ? std::move(dispatchPolicy) : std::make_unique<TransportPriorityDispatchPolicy>() }
{
	m_demandZones.emplace(District::NorthWest, DemandZone{ District::NorthWest });
	m_demandZones.emplace(District::NorthEast, DemandZone{ District::NorthEast });
	m_demandZones.emplace(District::SouthWest, DemandZone{ District::SouthWest });
	m_demandZones.emplace(District::SouthEast, DemandZone{ District::SouthEast });
}

void DeliverySystem::SetRewardPolicy(std::unique_ptr<IRewardPolicy> policy)
{
	if (!policy)
	{
		throw std::invalid_argument{ "Reward policy cannot be null" };
	}
	m_rewardPolicy = std::move(policy);
}

void DeliverySystem::SetDispatchPolicy(std::unique_ptr<IDispatchPolicy> policy)
{
	if (!policy)
	{
		throw std::invalid_argument{ "Dispatch policy cannot be null" };
	}
	m_dispatchPolicy = std::move(policy);
}

void DeliverySystem::RegisterClient(std::unique_ptr<BaseClient> client)
{
	if (!client)
	{
		throw std::invalid_argument{ "Client cannot be null" };
	}
	if (m_clients.Find(client->GetName()))
	{
		throw std::invalid_argument{ "Client already registered: " + std::string(client->GetName()) };
	}
	std::cout << "[EVENT] Client '" << client->GetName() << "' entered network in "
		<< client->GetDistrict() << "\n";
	m_clients.Add(std::move(client));
}

void DeliverySystem::RegisterCourier(std::unique_ptr<BaseCourier> courier)
{
	if (!courier)
	{
		throw std::invalid_argument{ "Courier cannot be null" };
	}
	if (m_couriers.Find(courier->GetName()))
	{
		throw std::invalid_argument{ "Courier already registered: " + std::string(courier->GetName()) };
	}
	const District district = courier->GetDistrict();
	std::cout << "[EVENT] Courier '" << courier->GetName() << "' ("
		<< ToString(courier->GetTransport()) << ") entered network in " << district << "\n";
	m_couriers.Add(std::move(courier));
	UpdateDemand(district);
	DispatchPendingOrders(district);
}

void DeliverySystem::SetClientOnline(std::string_view clientName, bool online)
{
	BaseClient* client = m_clients.Find(clientName);
	if (!client)
	{
		throw std::runtime_error{ "Client not found: " + std::string(clientName) };
	}
	if (online)
	{
		client->GoOnline();
		std::cout << "[EVENT] Client '" << clientName << "' is ONLINE\n";
	}
	else
	{
		client->GoOffline();
		std::cout << "[EVENT] Client '" << clientName << "' is OFFLINE\n";
	}
}

void DeliverySystem::SetCourierOnline(std::string_view courierName, bool online)
{
	BaseCourier* courier = m_couriers.Find(courierName);
	if (!courier)
	{
		throw std::runtime_error{ "Courier not found: " + std::string(courierName) };
	}
	const District district = courier->GetDistrict();
	if (online)
	{
		courier->GoOnline();
		std::cout << "[EVENT] Courier '" << courierName << "' is ONLINE in " << district << "\n";
		UpdateDemand(district);
		DispatchPendingOrders(district);
	}
	else
	{
		courier->GoOffline();
		std::cout << "[EVENT] Courier '" << courierName << "' is OFFLINE in " << district << "\n";
		UpdateDemand(district);
	}
}

void DeliverySystem::SetRoadStatus(Point a, Point b, bool isOpen)
{
	m_map.SetRoadStatus(a, b, isOpen);
	std::cout << "[EVENT] Road " << a << "-" << b << " is now "
		<< (isOpen ? "OPEN" : "CLOSED") << "\n";
}

std::shared_ptr<Zakaz> DeliverySystem::PlaceOrder(std::string_view clientName, double weight,
	bool isSpecial, std::string_view composition)
{
	BaseClient* client = m_clients.Find(clientName);
	if (!client)
	{
		throw std::runtime_error{ "Client not found: " + std::string(clientName) };
	}
	return PlaceOrder(clientName, client->GetAddress(), weight, isSpecial, composition);
}

std::shared_ptr<Zakaz> DeliverySystem::PlaceOrder(std::string_view clientName, Point address, double weight,
	bool isSpecial, std::string_view composition)
{
	BaseClient* client = m_clients.Find(clientName);
	if (!client)
	{
		throw std::runtime_error{ "Client not found: " + std::string(clientName) };
	}

	std::shared_ptr<Zakaz> order;
	if (isSpecial)
	{
		auto* express = dynamic_cast<IExpressCapable*>(client);
		if (!express)
		{
			throw ExpressOrderNotAllowedError{ client->GetName() };
		}
		order = express->MakeExpressZakaz(address, weight, composition);
	}
	else
	{
		auto* maker = dynamic_cast<IMakeZakaz*>(client);
		if (!maker)
		{
			throw std::runtime_error{ "Client cannot create orders: " + std::string(clientName) };
		}
		order = maker->MakeZakaz(address, weight, false, composition);
	}

	m_waitingOrders.push_back(order);
	m_allOrders.push_back(order);

	std::cout << "[EVENT] Order created: " << *order << " by '" << clientName << "'\n";
	UpdateDemand(order->GetDistrict());
	DispatchPendingOrders(order->GetDistrict());
	return order;
}

void DeliverySystem::CourierDeclineOrder(std::string_view courierName, int orderId)
{
	BaseCourier* courier = m_couriers.Find(courierName);
	if (!courier)
	{
		throw std::runtime_error{ "Courier not found: " + std::string(courierName) };
	}

	auto* declinable = dynamic_cast<IDeclinable*>(courier);
	if (!declinable)
	{
		throw CourierDeclineNotAllowedError{ courier->GetName() };
	}

	auto order = declinable->DeclineOrder(orderId);
	if (!order)
	{
		throw std::runtime_error{ "Order #" + std::to_string(orderId) + " is not assigned to " + std::string(courierName) };
	}

	m_waitingOrders.push_back(order);
	std::cout << "[EVENT] Courier '" << courierName << "' DECLINED order #" << orderId
		<< " -> returned to queue\n";

	UpdateDemand(order->GetDistrict());
	DispatchPendingOrders(order->GetDistrict(), courier);
}

void DeliverySystem::CompleteOrder(std::string_view courierName, int orderId)
{
	BaseCourier* courier = m_couriers.Find(courierName);
	if (!courier)
	{
		throw std::runtime_error{ "Courier not found: " + std::string(courierName) };
	}

	const auto it = std::ranges::find_if(m_allOrders, [orderId](const auto& o) {
		return o && o->GetId() == orderId;
	});
	if (it == m_allOrders.end())
	{
		throw std::runtime_error{ "Order not found: #" + std::to_string(orderId) };
	}

	const auto& order = *it;
	const District district = order->GetDistrict();
	const Cost reward = order->GetReward();

	if (!courier->CompleteOrder(orderId, reward))
	{
		throw std::runtime_error{ "Order #" + std::to_string(orderId) + " is not held by " + std::string(courierName) };
	}

	std::cout << "[EVENT] Courier '" << courierName << "' COMPLETED order #" << orderId
		<< " | reward=" << reward << " | new pos=" << courier->GetPosition() << "\n";

	UpdateDemand(district);
	DispatchPendingOrders(district);
}

void DeliverySystem::UpdateDemand(District district)
{
	const std::size_t activeOrders = static_cast<std::size_t>(std::ranges::count_if(
		m_allOrders, [district](const auto& order) {
			return order && order->GetDistrict() == district && order->IsActive();
		}));

	std::size_t totalCapacity = 0;
	for (const auto& courier : m_couriers.Items())
	{
		if (courier && courier->IsOnline() && courier->GetDistrict() == district)
		{
			totalCapacity += courier->GetMaxOrders();
		}
	}

	auto& zone = m_demandZones.at(district);
	zone.UpdateDemand(activeOrders, totalCapacity);
	if (zone.IsHighDemand())
	{
		std::cout << "  [SURGE] " << zone << "\n";
	}
}

void DeliverySystem::DispatchPendingOrders(District district, const BaseCourier* excludedCourier)
{
	for (auto it = m_waitingOrders.begin(); it != m_waitingOrders.end();)
	{
		const auto& order = *it;
		if (!order || !order->IsActive())
		{
			it = m_waitingOrders.erase(it);
			continue;
		}
		if (order->GetDistrict() != district)
		{
			++it;
			continue;
		}

		BaseCourier* selected = m_dispatchPolicy->SelectCourier(
			m_couriers.Items(), *order, m_map, excludedCourier);
		if (!selected)
		{
			++it;
			continue;
		}

		const int distKm = m_map.FindShortestDistance(
			selected->GetPosition(), order->GetAddress(), district);
		const DemandZone& zone = m_demandZones.at(district);
		const Cost reward = m_rewardPolicy->CalculateReward(*selected, *order, distKm, zone);

		if (selected->TakeOrder(order))
		{
			order->SetReward(reward);
			std::cout << "  [DISPATCH:" << m_dispatchPolicy->GetName() << "] Order #" << order->GetId()
				<< " -> '" << selected->GetName() << "' (" << ToString(selected->GetTransport())
				<< "), dist=" << distKm << "km, reward=" << reward << "\n";
			it = m_waitingOrders.erase(it);
		}
		else
		{
			++it;
		}
	}
}

const DemandZone& DeliverySystem::GetDemandZone(District district) const
{
	return m_demandZones.at(district);
}

void DeliverySystem::PrintSummary() const
{
	std::cout << "\n--- SYSTEM SUMMARY ---\n";
	std::cout << "Policies: dispatch=" << m_dispatchPolicy->GetName()
		<< ", reward=" << m_rewardPolicy->GetName() << "\n";
	std::cout << "Waiting in queue: " << m_waitingOrders.size() << "\n";
	for (const auto& [district, zone] : m_demandZones)
	{
		std::cout << "  " << zone << "\n";
	}
	for (const auto& courier : m_couriers.Items())
	{
		std::cout << "  " << *courier << " | earned=" << courier->GetTotalEarnings() << "\n";
	}
	std::cout << "----------------------\n";
}
