#include "zakaz.hpp"
#include "kurier.hpp"
#include <iostream>
using namespace std;

int Zakaz::global_id = 0;

Zakaz::Zakaz(int id)
{
	m_id = id;
	cout << "Delivery created #" << m_id << "\n";
}

Zakaz::~Zakaz() noexcept
{
	cout << "Delivery #" << m_id << " closed\n";
}

void Zakaz::FormZakaz(bool isspec)
{
	m_isSpecial = isspec;
	GloballIDIncrement();
	m_id = global_id;
	cout << "Delivery described #" << m_id << "\n";
}

void Zakaz::FormZakaz(bool isspec, int weight)
{
	m_isSpecial = isspec;
	m_weight = weight;
	GloballIDIncrement();
	m_id = global_id;
	cout << "Delivery described #" << m_id << "\n";
}

void Zakaz::aliveStatus()
{
	cout << "Delivery #" << m_id << " is alive!\n";
}

int Zakaz::getID()
{
	return m_id;
}

void Zakaz::CheckAbility(Kurier& kur)
{
	kur.CheckAbility(*this);
}

void Zakaz::GloballIDIncrement()
{
	global_id++;
}

bool Zakaz::IsSpecial()
{
	return m_isSpecial;
}