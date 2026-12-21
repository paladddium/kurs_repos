#include "CityMap.hpp"
#include "error.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <queue>
#include <stdexcept>
#include <utility>

CityMap::CityMap()
{
	m_horizontal.reserve(static_cast<std::size_t>(GRID_SIZE * BLOCKS_PER_SIDE));
	for (int y = 0; y < GRID_SIZE; ++y)
	{
		for (int x = 0; x < BLOCKS_PER_SIDE; ++x)
		{
			m_horizontal.emplace_back(Point{ x, y }, Point{ x + 1, y }, true);
		}
	}

	m_vertical.reserve(static_cast<std::size_t>(BLOCKS_PER_SIDE * GRID_SIZE));
	for (int y = 0; y < BLOCKS_PER_SIDE; ++y)
	{
		for (int x = 0; x < GRID_SIZE; ++x)
		{
			m_vertical.emplace_back(Point{ x, y }, Point{ x, y + 1 }, true);
		}
	}
}

CityMap::RoadIndex CityMap::GetRoadIndex(Point a, Point b) const
{
	if (a.x > b.x || (a.x == b.x && a.y > b.y))
	{
		std::swap(a, b);
	}

	if (a.x < 0 || a.y < 0 || b.x >= GRID_SIZE || b.y >= GRID_SIZE)
	{
		throw std::out_of_range{ "Road coordinates are out of City N bounds" };
	}

	const int dist = std::abs(b.x - a.x) + std::abs(b.y - a.y);
	if (dist != 1)
	{
		throw std::invalid_argument{ "Road must connect two adjacent intersections" };
	}

	if (b.x == a.x + 1)
	{
		return { true, static_cast<std::size_t>(a.y * BLOCKS_PER_SIDE + a.x) };
	}

	return { false, static_cast<std::size_t>(a.y * GRID_SIZE + a.x) };
}

Road& CityMap::GetRoadRef(Point a, Point b)
{
	const auto [isHorizontal, index] = GetRoadIndex(a, b);
	return isHorizontal ? m_horizontal[index] : m_vertical[index];
}

const Road& CityMap::GetRoadRef(Point a, Point b) const
{
	const auto [isHorizontal, index] = GetRoadIndex(a, b);
	return isHorizontal ? m_horizontal[index] : m_vertical[index];
}

int CityMap::CountClosedRoadsInBlock(int qx, int qy) const
{
	int closed = 0;
	if (!GetRoadRef(Point{ qx, qy }, Point{ qx + 1, qy }).IsOpen()) ++closed;
	if (!GetRoadRef(Point{ qx, qy + 1 }, Point{ qx + 1, qy + 1 }).IsOpen()) ++closed;
	if (!GetRoadRef(Point{ qx, qy }, Point{ qx, qy + 1 }).IsOpen()) ++closed;
	if (!GetRoadRef(Point{ qx + 1, qy }, Point{ qx + 1, qy + 1 }).IsOpen()) ++closed;
	return closed;
}

bool CityMap::IsRoadOpen(Point a, Point b) const
{
	return GetRoadRef(a, b).IsOpen();
}

void CityMap::SetRoadStatus(Point a, Point b, bool isOpen)
{
	if (a.x > b.x || (a.x == b.x && a.y > b.y))
	{
		std::swap(a, b);
	}

	Road& road = GetRoadRef(a, b);
	if (isOpen)
	{
		road.SetOpen(true);
		return;
	}

	if (!road.IsOpen())
	{
		return;
	}

	const bool isHorizontal = (b.x == a.x + 1);
	if (isHorizontal)
	{
		if (a.y > 0 && CountClosedRoadsInBlock(a.x, a.y - 1) >= 1)
		{
			throw RoadRuleViolationError{ "Block above already has a closed road" };
		}
		if (a.y < BLOCKS_PER_SIDE && CountClosedRoadsInBlock(a.x, a.y) >= 1)
		{
			throw RoadRuleViolationError{ "Block below already has a closed road" };
		}
	}
	else
	{
		if (a.x > 0 && CountClosedRoadsInBlock(a.x - 1, a.y) >= 1)
		{
			throw RoadRuleViolationError{ "Left block already has a closed road" };
		}
		if (a.x < BLOCKS_PER_SIDE && CountClosedRoadsInBlock(a.x, a.y) >= 1)
		{
			throw RoadRuleViolationError{ "Right block already has a closed road" };
		}
	}

	road.SetOpen(false);
}

std::vector<Point> CityMap::FindShortestPath(Point start, Point finish, District district) const
{
	if (!IsPointInDistrict(start, district) || !IsPointInDistrict(finish, district))
	{
		throw std::invalid_argument{ "Start and finish must belong to courier district" };
	}

	if (start == finish)
	{
		return { start };
	}

	std::array<std::array<bool, GRID_SIZE>, GRID_SIZE> visited{};
	std::array<std::array<Point, GRID_SIZE>, GRID_SIZE> parent{};
	std::queue<Point> q{};

	visited[static_cast<std::size_t>(start.y)][static_cast<std::size_t>(start.x)] = true;
	q.push(start);

	constexpr std::array<Point, 4> dirs{ { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };

	bool found = false;
	while (!q.empty() && !found)
	{
		const Point curr = q.front();
		q.pop();

		for (const Point& d : dirs)
		{
			const Point next{ curr.x + d.x, curr.y + d.y };
			if (!IsPointInDistrict(next, district))
			{
				continue;
			}

			const std::size_t nx = static_cast<std::size_t>(next.x);
			const std::size_t ny = static_cast<std::size_t>(next.y);
			if (visited[ny][nx] || !IsRoadOpen(curr, next))
			{
				continue;
			}

			visited[ny][nx] = true;
			parent[ny][nx] = curr;
			if (next == finish)
			{
				found = true;
				break;
			}
			q.push(next);
		}
	}

	if (!found)
	{
		throw NoRouteAvailableError{ "No open route inside district" };
	}

	std::vector<Point> path{};
	for (Point curr = finish; curr != start;
		curr = parent[static_cast<std::size_t>(curr.y)][static_cast<std::size_t>(curr.x)])
	{
		path.push_back(curr);
	}
	path.push_back(start);
	std::ranges::reverse(path);
	return path;
}

int CityMap::FindShortestDistance(Point start, Point finish, District district) const
{
	return static_cast<int>(FindShortestPath(start, finish, district).size()) - 1;
}
