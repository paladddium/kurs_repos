#pragma once

#include "CityTypes.hpp"
#include <cstddef>
#include <iostream>

class DemandZone
{
private:
	District m_district{ District::NorthWest };
	int m_demandLevel{ 0 };

public:
	explicit DemandZone(District district);

	[[nodiscard]] District GetDistrict() const { return m_district; }
	[[nodiscard]] int GetDemandLevel() const { return m_demandLevel; }
	[[nodiscard]] double GetCurrentCoeff() const;
	[[nodiscard]] bool IsHighDemand() const;

	void SetDemandLevel(int levelPercent);
	void UpdateDemand(std::size_t activeOrders, std::size_t totalCourierCapacity);
};

std::ostream& operator<<(std::ostream& out, const DemandZone& zone);
