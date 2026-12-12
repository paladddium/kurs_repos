#include "rubles.hpp"
#include <iostream>
#include <string>
using namespace std;

Cost::Cost(long long rubles, int copeks)
	: m_copeks{ rubles * 100 + copeks }
{}

ostream& operator<<(ostream& out, Cost cost)
{
	string info = "this Cost is: " + to_string(cost.m_copeks / 100) + " and " + to_string(cost.m_copeks % 100) + "\n";
	out << info;
	return out;
}