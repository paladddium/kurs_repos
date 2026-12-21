#pragma once

#include "CityTypes.hpp"
#include <iostream>
#include <string>
#include <string_view>

class Zakaz
{
private:
	inline static int s_nextId{ 0 };

	int m_id{ 0 };
	District m_district{ District::NorthWest };
	Point m_address{};
	std::string m_composition{};
	double m_weight{ 1.0 };
	bool m_isSpecial{ false };
	bool m_isActive{ true };

public:
	Zakaz(District district, Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order");
	~Zakaz() = default;

	void Close();

	[[nodiscard]] int GetId() const { return m_id; }
	[[nodiscard]] District GetDistrict() const { return m_district; }
	[[nodiscard]] Point GetAddress() const { return m_address; }
	[[nodiscard]] std::string_view GetComposition() const { return m_composition; }
	[[nodiscard]] double GetWeight() const { return m_weight; }
	[[nodiscard]] bool IsSpecial() const { return m_isSpecial; }
	[[nodiscard]] bool IsActive() const { return m_isActive; }

	[[nodiscard]] double CalcWeightCoeff() const;

	bool operator==(const Zakaz& other) const
	{
		return m_id == other.m_id;
	}

	friend std::ostream& operator<<(std::ostream& out, const Zakaz& z);
};
