#include "BaseClient.hpp"
#include "error.hpp"
#include "zakaz.hpp"
#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>

BaseClient::BaseClient(std::string_view name, District district, Point address)
	: m_name{ name }
	, m_district{ district }
	, m_address{ address }
{
	if (name.empty())
	{
		throw std::invalid_argument{ "Client name cannot be empty" };
	}
	if (!IsPointInDistrict(address, district))
	{
		throw std::invalid_argument{ "Client address does not belong to specified district" };
	}
}

BaseClient::BaseClient(const BaseClient& other)
	: m_name{ other.m_name }
	, m_district{ other.m_district }
	, m_address{ other.m_address }
	, m_isOnline{ other.m_isOnline }
{
	m_orders.reserve(other.m_orders.size());
	std::ranges::transform(other.m_orders, std::back_inserter(m_orders), [](const auto& order) {
		return order ? std::make_shared<Zakaz>(*order) : nullptr;
	});
}

BaseClient& BaseClient::operator=(const BaseClient& other)
{
	if (this == &other)
	{
		return *this;
	}
	m_name = other.m_name;
	m_district = other.m_district;
	m_address = other.m_address;
	m_isOnline = other.m_isOnline;
	m_orders.clear();
	m_orders.reserve(other.m_orders.size());
	std::ranges::transform(other.m_orders, std::back_inserter(m_orders), [](const auto& order) {
		return order ? std::make_shared<Zakaz>(*order) : nullptr;
	});
	return *this;
}

void BaseClient::CheckCanPlaceOrder() const
{
	if (!m_isOnline)
	{
		throw std::runtime_error{ "Offline client cannot place orders: " + m_name };
	}
	if (GetActiveOrderCount() >= GetMaxOrders())
	{
		throw NoNewOrdersAvailable{ m_name };
	}
}

void BaseClient::AddOrder(std::shared_ptr<Zakaz> order)
{
	m_orders.push_back(std::move(order));
}

std::size_t BaseClient::GetActiveOrderCount() const
{
	return static_cast<std::size_t>(std::ranges::count_if(m_orders, [](const auto& order) {
		return order && order->IsActive();
	}));
}

void BaseClient::GoOnline()
{
	m_isOnline = true;
}

void BaseClient::GoOffline()
{
	if (GetActiveOrderCount() > 0)
	{
		throw ClientHasActiveOrdersError{ m_name };
	}
	m_isOnline = false;
}

void BaseClient::PrintOrders() const
{
	std::ranges::for_each(m_orders, [this](const auto& order) {
		std::cout << "Client " << this->GetName() << " has: " << *order << "\n";
	});
}

std::ostream& operator<<(std::ostream& out, const BaseClient& client)
{
	return out << client.About();
}
