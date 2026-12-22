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

std::shared_ptr<Zakaz> BaseCourier::ReleaseOrder(int orderId)
{
	CleanupInactiveOrders();
	const auto it = std::ranges::find_if(m_orders, [orderId](const std::weak_ptr<Zakaz>& wp) {
		const auto sp = wp.lock();
		return sp && sp->GetId() == orderId;
	});

	if (it == m_orders.end())
	{
		return nullptr;
	}

	auto sp = it->lock();
	if (sp)
	{
		sp->MarkWaiting();
	}
	m_orders.erase(it);
	return sp;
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

std::vector<int> BaseCourier::GetActiveOrderIds() const
{
	std::vector<int> ids;
	for (const auto& wp : m_orders)
	{
		if (const auto sp = wp.lock(); sp && sp->IsActive())
		{
			ids.push_back(sp->GetId());
		}
	}
	return ids;
}

void BaseCourier::SetAbilityPolicy(std::function<bool(const Zakaz&)> policy)
{
	m_abilityPolicy = std::move(policy);
}

bool BaseCourier::CanTakeOrder(const Zakaz& order) const
{
	if (!m_isOnline || order.GetStatus() != OrderStatus::Waiting)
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
	order->MarkAssigned();
	m_orders.push_back(order);
	return true;
}

bool BaseCourier::CompleteOrder(int orderId, Cost reward)
{
	CleanupInactiveOrders();
	const auto it = std::ranges::find_if(m_orders, [orderId](const std::weak_ptr<Zakaz>& wp) {
		const auto sp = wp.lock();
		return sp && sp->GetId() == orderId;
	});

	if (it == m_orders.end())
	{
		return false;
	}

	auto sp = it->lock();
	if (!sp)
	{
		m_orders.erase(it);
		return false;
	}

	sp->Close();
	sp->SetReward(reward);
	m_position = sp->GetAddress();
	m_totalEarnings += reward;
	m_orders.erase(it);
	return true;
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
