#pragma once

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
