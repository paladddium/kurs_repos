#pragma once

#include "CityTypes.hpp"
#include "Road.hpp"
#include <cstddef>
#include <vector>

class CityMap
{
public:
	static constexpr int GRID_SIZE{ 9 };
	static constexpr int BLOCKS_PER_SIDE{ 8 };

private:
	struct RoadIndex
	{
		bool isHorizontal{};
		std::size_t index{};
	};

	std::vector<Road> m_horizontal{};
	std::vector<Road> m_vertical{};

	[[nodiscard]] RoadIndex GetRoadIndex(Point a, Point b) const;
	[[nodiscard]] Road& GetRoadRef(Point a, Point b);
	[[nodiscard]] const Road& GetRoadRef(Point a, Point b) const;
	[[nodiscard]] int CountClosedRoadsInBlock(int qx, int qy) const;

public:
	CityMap();

	[[nodiscard]] bool IsRoadOpen(Point a, Point b) const;
	void SetRoadStatus(Point a, Point b, bool isOpen);

	[[nodiscard]] std::vector<Point> FindShortestPath(Point start, Point finish, District district) const;
	[[nodiscard]] int FindShortestDistance(Point start, Point finish, District district) const;
};
