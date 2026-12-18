#include "rubles.hpp"
#include <iostream>
#include <string>

using namespace std;

Cost::Cost(long long rubles, int copeks)
	: m_copeks{ rubles * 100 + copeks }
{
}

ostream& operator<<(ostream& out, Cost cost)
{
	long long rub = cost.m_copeks / 100;
	long long cop = cost.m_copeks % 100;
	out << rub << "." << (cop < 10 ? "0" : "") << cop << " rub.";
	return out;
}
