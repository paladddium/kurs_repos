#include "zakaz.hpp"
#include <algorithm>
#include <stdexcept>
#include <variant>

Zakaz::Zakaz(District district, Point address, double weight,
	bool isSpecial, std::string_view composition)
	: m_id{ ++s_nextId }
	, m_district{ district }
	, m_address{ address }
	, m_composition{ composition.empty() ? "Standard order" : std::string(composition) }
	, m_weight{ weight }
	, m_isSpecial{ isSpecial }
{
	if (!IsPointInDistrict(address, district))
	{
		throw std::invalid_argument{ "Order address does not belong to specified district" };
	}
	if (weight <= 0.0)
	{
		throw std::invalid_argument{ "Order weight must be positive" };
	}
}

void Zakaz::MarkAssigned()
{
	if (m_status == OrderStatus::Completed)
	{
		throw std::logic_error{ "Cannot assign a completed order" };
	}
	m_status = OrderStatus::Assigned;
}

void Zakaz::MarkWaiting()
{
	if (m_status == OrderStatus::Completed)
	{
		throw std::logic_error{ "Cannot reopen a completed order" };
	}
	m_status = OrderStatus::Waiting;
}

void Zakaz::Close()
{
	m_status = OrderStatus::Completed;
}

void Zakaz::SetReward(Cost reward)
{
	m_reward = reward;
	std::visit([reward](auto& payment) {
		if constexpr (requires { payment.amount; })
		{
			payment.amount = reward;
		}
	}, m_payment);
}

double Zakaz::CalcWeightCoeff() const
{
	const double capped = std::min(m_weight, 25.0);
	const int steps = static_cast<int>(capped) / 5;
	return 1.0 + static_cast<double>(steps) * 0.1;
}

std::ostream& operator<<(std::ostream& out, const Zakaz& z)
{
	out << "Zakaz #" << z.m_id
		<< " [" << z.m_district << " " << z.m_address
		<< ", \"" << z.m_composition << "\""
		<< ", weight=" << z.m_weight << "kg"
		<< ", special=" << std::boolalpha << z.m_isSpecial
		<< ", status=" << ToString(z.m_status) << "]";
	return out;
}
