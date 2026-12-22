#pragma once

#include "BaseClient.hpp"
#include "BaseCourier.hpp"
#include "CityMap.hpp"
#include "CityTypes.hpp"
#include "DemandZone.hpp"
#include "IDispatchPolicy.hpp"
#include "IRewardPolicy.hpp"
#include "manager.hpp"
#include "zakaz.hpp"

#include <list>
#include <map>
#include <memory>
#include <string_view>
#include <vector>

class DeliverySystem
{
private:
	CityMap m_map{};
	std::map<District, DemandZone> m_demandZones{};
	Manager<BaseClient> m_clients{ "Clients" };
	Manager<BaseCourier> m_couriers{ "Couriers" };
	std::list<std::shared_ptr<Zakaz>> m_waitingOrders{};
	std::vector<std::shared_ptr<Zakaz>> m_allOrders{};
	std::unique_ptr<IRewardPolicy> m_rewardPolicy{};
	std::unique_ptr<IDispatchPolicy> m_dispatchPolicy{};

	void UpdateDemand(District district);
	void DispatchPendingOrders(District district, const BaseCourier* excludedCourier = nullptr);

public:
	DeliverySystem(
		std::unique_ptr<IRewardPolicy> rewardPolicy = nullptr,
		std::unique_ptr<IDispatchPolicy> dispatchPolicy = nullptr);

	void SetRewardPolicy(std::unique_ptr<IRewardPolicy> policy);
	void SetDispatchPolicy(std::unique_ptr<IDispatchPolicy> policy);

	void RegisterClient(std::unique_ptr<BaseClient> client);
	void RegisterCourier(std::unique_ptr<BaseCourier> courier);

	void SetClientOnline(std::string_view clientName, bool online);
	void SetCourierOnline(std::string_view courierName, bool online);
	void SetRoadStatus(Point a, Point b, bool isOpen);

	std::shared_ptr<Zakaz> PlaceOrder(std::string_view clientName, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order");
	std::shared_ptr<Zakaz> PlaceOrder(std::string_view clientName, Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order");

	void CourierDeclineOrder(std::string_view courierName, int orderId);
	void CompleteOrder(std::string_view courierName, int orderId);

	[[nodiscard]] const CityMap& GetMap() const { return m_map; }
	[[nodiscard]] const DemandZone& GetDemandZone(District district) const;
	[[nodiscard]] const Manager<BaseClient>& GetClients() const { return m_clients; }
	[[nodiscard]] const Manager<BaseCourier>& GetCouriers() const { return m_couriers; }
	[[nodiscard]] const std::list<std::shared_ptr<Zakaz>>& GetWaitingOrders() const { return m_waitingOrders; }
	[[nodiscard]] const std::vector<std::shared_ptr<Zakaz>>& GetAllOrders() const { return m_allOrders; }

	void PrintSummary() const;
};
