#pragma once

#include "CityTypes.hpp"
#include <iostream>

class Road
{
private:
	Point m_from{};
	Point m_to{};
	bool m_isOpen{ true };

public:
	Road(Point from, Point to, bool isOpen = true);

	[[nodiscard]] Point GetFrom() const { return m_from; }
	[[nodiscard]] Point GetTo() const { return m_to; }
	[[nodiscard]] bool IsOpen() const { return m_isOpen; }

	void SetOpen(bool isOpen) { m_isOpen = isOpen; }
};

std::ostream& operator<<(std::ostream& out, const Road& road);
