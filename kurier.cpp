#include "kurier.hpp"
#include "zakaz.hpp"
#include <memory>
#include <iostream>
#include <utility>

using namespace std;

Kurier::Kurier(string_view name, std::unique_ptr<IAbility> ability,
	std::function<bool(const Zakaz&)> policy)
	: m_ability{ std::move(ability) }
	, m_abilityPolicy{ std::move(policy) }
	, m_name{ name }
{
	cout << "Courier '" << m_name << "' online.\n";
}

Kurier::~Kurier() noexcept
{
	cout << "Courier '" << m_name << "' offline.\n";
}

void Kurier::SetAbilityPolicy(std::function<bool(const Zakaz&)> policy)
{
	m_abilityPolicy = std::move(policy);
}

void Kurier::getZakaz(shared_ptr<Zakaz> z)
{
	if (m_activeCount < m_limit)
	{
		m_zList[m_activeCount] = z;
		cout << "Courier '" << m_name << "' got delivery #" << z->getID() << "\n";
		m_activeCount++;
	}
	else
	{
		cout << "Courier '" << m_name << "' tried to get more delivery than limit!\n";
	}
}

void Kurier::checkZakaz() const
{
	for (int i = 0; i < m_limit; i++)
	{
		if (auto ptr_temp = m_zList[i].lock())
		{
			cout << "Zakaz #" << ptr_temp->getID() << " is handled\n";
		}
		else
		{
			cout << i << "th Zakaz was lost\n";
		}
	}
}

void Kurier::CheckAbility(Zakaz& z)
{
	bool canDeliver = m_abilityPolicy ? m_abilityPolicy(z) : (m_ability && m_ability->Ability());
	string ability = canDeliver ? "ABLE" : "NOT ABLE";
	cout << "Kurier " << m_name << " is " << ability << " to realize #" << z.getID() << " zakaz\n";
}

bool AbilityBicycle::Ability()
{
	return false;
}

bool AbilityCar::Ability()
{
	return true;
}
