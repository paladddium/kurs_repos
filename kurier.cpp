#include "kurier.hpp"
#include "zakaz.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

Kurier::Kurier(std::string_view name, std::unique_ptr<IAbility> ability,
	std::function<bool(const Zakaz&)> policy)
	: m_name{ name }
	, m_ability{ std::move(ability) }
	, m_abilityPolicy{ std::move(policy) }
{
	if (name.empty())
	{
		throw std::invalid_argument{ "Courier name cannot be empty" };
	}
}

void Kurier::SetAbilityPolicy(std::function<bool(const Zakaz&)> policy)
{
	m_abilityPolicy = std::move(policy);
}

bool Kurier::CanDeliver(const Zakaz& order) const
{
	if (m_abilityPolicy)
	{
		return m_abilityPolicy(order);
	}
	return m_ability && m_ability->CanDeliver(order);
}

bool Kurier::TakeOrder(const std::shared_ptr<Zakaz>& order)
{
	if (!order || m_activeCount >= MAX_LIMIT || !CanDeliver(*order))
	{
		return false;
	}
	m_orders[m_activeCount++] = order;
	return true;
}

void Kurier::PrintOrders() const
{
	for (std::size_t i = 0; i < m_activeCount; ++i)
	{
		if (auto active = m_orders[i].lock())
		{
			std::cout << "Courier '" << m_name << "' handles " << *active << "\n";
		}
		else
		{
			std::cout << "Courier '" << m_name << "' slot #" << i << " expired\n";
		}
	}
}

bool AbilityBicycle::CanDeliver(const Zakaz& order) const
{
	return !order.IsSpecial() && order.GetWeight() <= 10;
}

bool AbilityCar::CanDeliver(const Zakaz&) const
{
	return true;
}
