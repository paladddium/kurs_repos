#pragma once

#include "CityTypes.hpp"
#include "rubles.hpp"
#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

class Zakaz;

enum class TransportType
{
	Foot,
	Bicycle,
	Moto,
	Auto
};

[[nodiscard]] constexpr std::string_view ToString(TransportType type)
{
	switch (type)
	{
	case TransportType::Foot: return "Foot";
	case TransportType::Bicycle: return "Bicycle";
	case TransportType::Moto: return "Moto";
	case TransportType::Auto: return "Auto";
	}
	return "Unknown";
}

[[nodiscard]] constexpr int GetTransportPriority(TransportType type)
{
	switch (type)
	{
	case TransportType::Foot: return 1;
	case TransportType::Bicycle: return 2;
	case TransportType::Moto: return 3;
	case TransportType::Auto: return 4;
	}
	return 0;
}

class BaseCourier
{
private:
	std::string m_name{};
	TransportType m_transport{ TransportType::Foot };
	District m_district{ District::NorthWest };
	Point m_position{};
	bool m_isOnline{ true };
	Cost m_totalEarnings{};
	std::vector<std::weak_ptr<Zakaz>> m_orders{};
	std::function<bool(const Zakaz&)> m_abilityPolicy{};

	void CleanupInactiveOrders();

protected:
	BaseCourier(const BaseCourier&) = delete;
	BaseCourier& operator=(const BaseCourier&) = delete;
	BaseCourier(BaseCourier&&) noexcept = default;
	BaseCourier& operator=(BaseCourier&&) noexcept = default;

	std::shared_ptr<Zakaz> ReleaseOrder(int orderId);

public:
	BaseCourier(std::string_view name, TransportType transport,
		District district, Point startPosition,
		std::function<bool(const Zakaz&)> policy = nullptr);
	virtual ~BaseCourier() = default;

	[[nodiscard]] virtual std::size_t GetMaxOrders() const = 0;
	[[nodiscard]] virtual int GetRatePerKm() const = 0;
	[[nodiscard]] virtual bool CanTakeSpecialOrders() const = 0;
	[[nodiscard]] virtual std::string About() const = 0;

	[[nodiscard]] std::string_view GetName() const { return m_name; }
	[[nodiscard]] TransportType GetTransport() const { return m_transport; }
	[[nodiscard]] int GetPriority() const { return GetTransportPriority(m_transport); }
	[[nodiscard]] District GetDistrict() const { return m_district; }
	[[nodiscard]] Point GetPosition() const { return m_position; }
	[[nodiscard]] bool IsOnline() const { return m_isOnline; }
	[[nodiscard]] Cost GetTotalEarnings() const { return m_totalEarnings; }
	[[nodiscard]] std::size_t GetActiveOrderCount() const;
	[[nodiscard]] std::size_t GetFreeSlots() const;
	[[nodiscard]] std::vector<int> GetActiveOrderIds() const;

	void SetAbilityPolicy(std::function<bool(const Zakaz&)> policy);
	[[nodiscard]] bool CanTakeOrder(const Zakaz& order) const;
	bool TakeOrder(const std::shared_ptr<Zakaz>& order);
	bool CompleteOrder(int orderId, Cost reward);

	void GoOnline();
	void GoOffline();
};

std::ostream& operator<<(std::ostream& out, const BaseCourier& courier);
