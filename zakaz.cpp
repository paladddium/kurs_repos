#include "zakaz.hpp"
#include <stdexcept>

Zakaz::Zakaz(int weight, bool isSpecial)
	: m_id{ ++s_nextId }
	, m_weight{ weight }
	, m_isSpecial{ isSpecial }
{
	if (weight <= 0)
	{
		throw std::invalid_argument{ "Order weight must be positive" };
	}
}

void Zakaz::Close()
{
	m_isActive = false;
}

std::ostream& operator<<(std::ostream& out, const Zakaz& z)
{
	out << "Zakaz #" << z.m_id
		<< " (special=" << std::boolalpha << z.m_isSpecial
		<< ", weight=" << z.m_weight << "kg"
		<< ", active=" << z.m_isActive << ")";
	return out;
}
