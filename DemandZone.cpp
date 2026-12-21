#include "DemandZone.hpp"
#include <algorithm>
#include <stdexcept>

DemandZone::DemandZone(District district)
	: m_district{ district }
{}

double DemandZone::GetCurrentCoeff() const
{
	if (m_demandLevel < 50)
	{
		return 1.0;
	}
	const int capped = std::min(m_demandLevel, 150);
	const int steps = (capped - 50) / 10;
	return 1.0 + static_cast<double>(steps) * 0.2;
}

bool DemandZone::IsHighDemand() const
{
	return GetCurrentCoeff() > 1.0;
}

void DemandZone::SetDemandLevel(int levelPercent)
{
	if (levelPercent < 0)
	{
		throw std::invalid_argument{ "Demand level cannot be negative" };
	}
	m_demandLevel = levelPercent;
}

void DemandZone::UpdateDemand(std::size_t activeOrders, std::size_t totalCourierCapacity)
{
	if (activeOrders == 0)
	{
		m_demandLevel = 0;
		return;
	}
	if (totalCourierCapacity == 0)
	{
		m_demandLevel = 100;
		return;
	}

	const std::size_t percent = (activeOrders * 100) / totalCourierCapacity;
	m_demandLevel = static_cast<int>(percent);
}

std::ostream& operator<<(std::ostream& out, const DemandZone& zone)
{
	out << "DemandZone [" << zone.GetDistrict()
		<< ", load=" << zone.GetDemandLevel() << "%"
		<< ", coeff=" << zone.GetCurrentCoeff() << "]";
	return out;
}
