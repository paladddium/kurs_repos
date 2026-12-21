#include "Road.hpp"
#include <utility>

Road::Road(Point from, Point to, bool isOpen)
	: m_from{ from }
	, m_to{ to }
	, m_isOpen{ isOpen }
{
	if (m_from.x > m_to.x || (m_from.x == m_to.x && m_from.y > m_to.y))
	{
		std::swap(m_from, m_to);
	}
}

std::ostream& operator<<(std::ostream& out, const Road& road)
{
	out << "Road " << road.GetFrom() << "-" << road.GetTo()
		<< " [" << (road.IsOpen() ? "OPEN" : "CLOSED") << "]";
	return out;
}
