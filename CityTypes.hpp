#pragma once

#include <iostream>
#include <stdexcept>
#include <string_view>

enum class District
{
	NorthWest,
	NorthEast,
	SouthWest,
	SouthEast
};

[[nodiscard]] inline std::string_view ToString(District district)
{
	switch (district)
	{
	case District::NorthWest: return "NorthWest";
	case District::NorthEast: return "NorthEast";
	case District::SouthWest: return "SouthWest";
	case District::SouthEast: return "SouthEast";
	}
	return "Unknown";
}

inline std::ostream& operator<<(std::ostream& out, District district)
{
	return out << ToString(district);
}

struct Point
{
	int x{ 0 };
	int y{ 0 };

	bool operator==(const Point& other) const = default;
};

inline std::ostream& operator<<(std::ostream& out, Point p)
{
	return out << "(" << p.x << ", " << p.y << ")";
}

struct DistrictBounds
{
	int minX{};
	int maxX{};
	int minY{};
	int maxY{};
};

[[nodiscard]] constexpr DistrictBounds GetDistrictBounds(District district)
{
	switch (district)
	{
	case District::NorthWest: return { 0, 4, 0, 4 };
	case District::NorthEast: return { 4, 8, 0, 4 };
	case District::SouthWest: return { 0, 4, 4, 8 };
	case District::SouthEast: return { 4, 8, 4, 8 };
	}
	return { 0, 0, 0, 0 };
}

[[nodiscard]] constexpr bool IsPointInDistrict(Point p, District district)
{
	const auto bounds = GetDistrictBounds(district);
	return p.x >= bounds.minX && p.x <= bounds.maxX
		&& p.y >= bounds.minY && p.y <= bounds.maxY;
}
