#pragma once

#include <iostream>

class Zakaz
{
private:
	inline static int s_nextId{ 0 };

	int m_id{ 0 };
	int m_weight{ 0 };
	bool m_isSpecial{ false };
	bool m_isActive{ true };

public:
	explicit Zakaz(int weight = 1, bool isSpecial = false);
	~Zakaz() = default;

	void Close();

	[[nodiscard]] int GetId() const { return m_id; }
	[[nodiscard]] int GetWeight() const { return m_weight; }
	[[nodiscard]] bool IsSpecial() const { return m_isSpecial; }
	[[nodiscard]] bool IsActive() const { return m_isActive; }

	bool operator==(const Zakaz& other) const
	{
		return m_id == other.m_id;
	}

	friend std::ostream& operator<<(std::ostream& out, const Zakaz& z);
};
