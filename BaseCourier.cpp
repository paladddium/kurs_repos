#include "BaseCourier.hpp"
#include "error.hpp"
#include "zakaz.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

BaseCourier::BaseCourier(std::string_view name, TransportType transport,
	District district, Point startPosition,
	std::function<bool(const Zakaz&)> policy)
	: m_name{ name }
	, m_transport{ transport }
	, m_district{ district }
	, m_position{ startPosition }
	, m_abilityPolicy{ std::move(policy) }
{
	if (name.empty())
	{
		throw std::invalid_argument{ "Courier name cannot be empty" };
	}
	if (!IsPointInDistrict(startPosition, district))
	{
		throw std::invalid_argument{ "Courier start position does not belong to district" };
	}
}

void BaseCourier::CleanupInactiveOrders()
{
	std::erase_if(m_orders, [](const std::weak_ptr<Zakaz>& wp) {
		const auto sp = wp.lock();
		return !sp || !sp->IsActive();
	});
}

std::size_t BaseCourier::GetActiveOrderCount() const
{
	return static_cast<std::size_t>(std::ranges::count_if(m_orders, [](const std::weak_ptr<Zakaz>& wp) {
		const auto sp = wp.lock();
		return sp && sp->IsActive();
	}));
}

std::size_t BaseCourier::GetFreeSlots() const
{
	const std::size_t active = GetActiveOrderCount();
	return active >= GetMaxOrders() ? 0 : (GetMaxOrders() - active);
}

void BaseCourier::SetAbilityPolicy(std::function<bool(const Zakaz&)> policy)
{
	m_abilityPolicy = std::move(policy);
}

bool BaseCourier::CanTakeOrder(const Zakaz& order) const
{
	if (!m_isOnline || !order.IsActive())
	{
		return false;
	}
	if (order.GetDistrict() != m_district)
	{
		return false;
	}
	if (GetActiveOrderCount() >= GetMaxOrders())
	{
		return false;
	}
	if (order.IsSpecial() && !CanTakeSpecialOrders())
	{
		return false;
	}
	if (m_abilityPolicy && !m_abilityPolicy(order))
	{
		return false;
	}
	return true;
}

bool BaseCourier::TakeOrder(const std::shared_ptr<Zakaz>& order)
{
	CleanupInactiveOrders();
	if (!order || !CanTakeOrder(*order))
	{
		return false;
	}
	m_orders.push_back(order);
	return true;
}

std::shared_ptr<Zakaz> BaseCourier::DeclineOrder(int orderId)
{
	if (!CanDeclineOrders())
	{
		throw CourierDeclineNotAllowedError{ m_name };
	}

	CleanupInactiveOrders();
	for (auto it = m_orders.begin(); it != m_orders.end(); ++it)
	{
		if (auto sp = it->lock(); sp && sp->GetId() == orderId)
		{
			m_orders.erase(it);
			return sp;
		}
	}
	return nullptr;
}

bool BaseCourier::CompleteOrder(int orderId, Cost reward)
{
	CleanupInactiveOrders();
	for (auto it = m_orders.begin(); it != m_orders.end(); ++it)
	{
		if (auto sp = it->lock(); sp && sp->GetId() == orderId)
		{
			sp->Close();
			m_position = sp->GetAddress();
			m_totalEarnings += reward;
			m_orders.erase(it);
			return true;
		}
	}
	return false;
}

void BaseCourier::GoOnline()
{
	m_isOnline = true;
}

void BaseCourier::GoOffline()
{
	CleanupInactiveOrders();
	if (GetActiveOrderCount() > 0)
	{
		throw CourierHasActiveOrdersError{ m_name };
	}
	m_isOnline = false;
}

std::ostream& operator<<(std::ostream& out, const BaseCourier& courier)
{
	return out << courier.About();
}
