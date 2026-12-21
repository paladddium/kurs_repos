#include "rubles.hpp"

Cost::Cost(long long rubles, int copeks)
	: m_copeks{ rubles * 100 + copeks }
{}

std::ostream& operator<<(std::ostream& out, Cost cost)
{
	if (cost.m_copeks < 0)
	{
		out << '-';
	}
	const long long absCopeks = cost.m_copeks < 0 ? -cost.m_copeks : cost.m_copeks;
	const long long rub = absCopeks / 100;
	const long long cop = absCopeks % 100;
	out << rub << '.' << (cop < 10 ? "0" : "") << cop << " rub.";
	return out;
}
