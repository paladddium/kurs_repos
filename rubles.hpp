#pragma once
#include <compare>
#include <iostream>
#include <array>
#include <span>
#include <variant>
#include <string>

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

// 1. std::array: фиксированные тарифы (Обычный, Срочный, Тяжеловесный)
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

inline Cost GetTariff(TariffType type)
{
	return BASE_TARIFFS[static_cast<std::size_t>(type)];
}

// 1. std::span: подсчёт суммы по любому непрерывному диапазону (array, vector, срез)
inline Cost CalcTotalCost(std::span<const Cost> costs)
{
	Cost total{};
	for (const Cost& c : costs)
	{
		total += c;
	}
	return total;
}

// 3. std::variant: варианты оплаты доставки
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
