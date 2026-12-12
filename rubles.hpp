#pragma once
#include <compare>
#include <iostream>
class Cost
{
	private:
		long long m_copeks{ 0 };

	public:
		Cost() = default;

		explicit Cost(long long rubles, int copeks = 0);

		Cost& operator+=(Cost other)
		{
			m_copeks += other.m_copeks;
			return *this;
		}

		friend Cost operator+(Cost left, Cost right)
		{
			left += right;
			return left;
		}

		bool operator==(const Cost& other) const
		{
			return m_copeks == other.m_copeks;
		}

		auto operator<=>(const Cost&) const = default;

		friend std::ostream& operator<<(std::ostream& out, Cost cost);
};