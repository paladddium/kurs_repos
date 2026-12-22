#pragma once

#include "calc.hpp"
#include <array>
#include <compare>
#include <iostream>
#include <span>
#include <string>
#include <variant>

class Cost
{
private:
	long long m_copeks{ 0 };

public:
	Cost() = default;
	explicit Cost(long long rubles, int copeks = 0);

	[[nodiscard]] static Cost FromCopeks(long long totalCopeks);
	[[nodiscard]] long long GetTotalCopeks() const { return m_copeks; }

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

	friend Cost operator*(Cost price, double factor);
	friend Cost operator*(double factor, Cost price) { return price * factor; }
	friend Cost operator*(Cost price, int count) { return price * static_cast<double>(count); }
	friend Cost operator*(int count, Cost price) { return price * count; }

	bool operator==(const Cost& other) const = default;
	auto operator<=>(const Cost& other) const = default;

	friend std::ostream& operator<<(std::ostream& out, Cost cost);
};

enum class TariffType
{
	eStandard,
	eExpress,
	eHeavy
};

inline const std::array<Cost, 3> BASE_TARIFFS{
	Cost{ 300, 0 },
	Cost{ 600, 0 },
	Cost{ 1000, 0 }
};

[[nodiscard]] inline Cost GetTariff(TariffType type)
{
	return BASE_TARIFFS[static_cast<std::size_t>(type)];
}

[[nodiscard]] inline Cost CalcTotalCost(std::span<const Cost> costs)
{
	Cost total{};
	for (const Cost& c : costs)
	{
		total += c;
	}
	return total;
}

struct CashPayment
{
	Cost amount{};
};

struct CardPayment
{
	Cost amount{};
	std::string cardMask{};
};

struct CorporateBill
{
	std::string companyName{};
	std::string invoiceNumber{};
};

using PaymentMethod = std::variant<CashPayment, CardPayment, CorporateBill>;
