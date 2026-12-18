#pragma once
#include <iostream>

class Kurier;

class Zakaz
{
private:
	static int global_id;
	int m_id{ 0 };
	bool m_isSpecial{ false };
	int m_weight{ 0 };

public:
	Zakaz(int id = 0);
	~Zakaz() noexcept;

	static void GloballIDIncrement();
	void FormZakaz(bool isspec);
	void FormZakaz(bool isspec, int weight);
	void aliveStatus();

	[[nodiscard]] int getID() const { return m_id; }
	[[nodiscard]] bool IsSpecial() const { return m_isSpecial; }
	[[nodiscard]] int GetWeight() const { return m_weight; }

	void CheckAbility(Kurier&);

	bool operator==(const Zakaz& other) const
	{
		return m_id == other.m_id;
	}

	friend std::ostream& operator<<(std::ostream& out, const Zakaz& z)
	{
		out << "Zakaz #" << z.m_id << " (special=" << std::boolalpha << z.m_isSpecial
			<< ", weight=" << z.m_weight << "kg)";
		return out;
	}
};
