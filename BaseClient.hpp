#pragma once

#include "CityTypes.hpp"
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

class Zakaz;

class BaseClient
{
private:
	std::string m_name{};
	District m_district{ District::NorthWest };
	Point m_address{};
	bool m_isOnline{ true };
	std::vector<std::shared_ptr<Zakaz>> m_orders{};

protected:
	BaseClient(const BaseClient&) = default;
	BaseClient(BaseClient&&) noexcept = default;
	BaseClient& operator=(const BaseClient&) = default;
	BaseClient& operator=(BaseClient&&) noexcept = default;

	void CheckCanPlaceOrder() const;
	void AddOrder(std::shared_ptr<Zakaz> order);

public:
	BaseClient(std::string_view name, District district, Point address);
	virtual ~BaseClient() = default;

	[[nodiscard]] virtual std::size_t GetMaxOrders() const = 0;
	[[nodiscard]] virtual std::unique_ptr<BaseClient> Clone() const = 0;
	[[nodiscard]] virtual std::string About() const = 0;

	[[nodiscard]] std::string_view GetName() const { return m_name; }
	[[nodiscard]] District GetDistrict() const { return m_district; }
	[[nodiscard]] Point GetAddress() const { return m_address; }
	[[nodiscard]] bool IsOnline() const { return m_isOnline; }
	[[nodiscard]] std::size_t GetActiveOrderCount() const;
	[[nodiscard]] const std::vector<std::shared_ptr<Zakaz>>& GetOrders() const { return m_orders; }

	void GoOnline();
	void GoOffline();
	void PrintOrders() const;
};

std::ostream& operator<<(std::ostream& out, const BaseClient& client);
