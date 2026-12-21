#pragma once

#include "CityTypes.hpp"
#include "rubles.hpp"
#include <iostream>
#include <string>
#include <string_view>

enum class OrderStatus
{
	Waiting,
	Assigned,
	Completed
};

[[nodiscard]] constexpr std::string_view ToString(OrderStatus status)
{
	switch (status)
	{
	case OrderStatus::Waiting: return "Waiting";
	case OrderStatus::Assigned: return "Assigned";
	case OrderStatus::Completed: return "Completed";
	}
	return "Unknown";
}

class Zakaz
{
private:
	inline static int s_nextId{ 0 };

	int m_id{ 0 };
	District m_district{ District::NorthWest };
	Point m_address{};
	std::string m_composition{};
	double m_weight{ 1.0 };
	bool m_isSpecial{ false };
	OrderStatus m_status{ OrderStatus::Waiting };
	Cost m_reward{};
	PaymentMethod m_payment{ CashPayment{} };

public:
	Zakaz(District district, Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order");
	~Zakaz() = default;

	void MarkAssigned();
	void MarkWaiting();
	void Close();
	void SetReward(Cost reward) { m_reward = reward; }
	void SetPaymentMethod(PaymentMethod payment) { m_payment = std::move(payment); }

	[[nodiscard]] int GetId() const { return m_id; }
	[[nodiscard]] District GetDistrict() const { return m_district; }
	[[nodiscard]] Point GetAddress() const { return m_address; }
	[[nodiscard]] std::string_view GetComposition() const { return m_composition; }
	[[nodiscard]] double GetWeight() const { return m_weight; }
	[[nodiscard]] bool IsSpecial() const { return m_isSpecial; }
	[[nodiscard]] OrderStatus GetStatus() const { return m_status; }
	[[nodiscard]] bool IsActive() const { return m_status != OrderStatus::Completed; }
	[[nodiscard]] Cost GetReward() const { return m_reward; }
	[[nodiscard]] const PaymentMethod& GetPaymentMethod() const { return m_payment; }

	[[nodiscard]] double CalcWeightCoeff() const;

	bool operator==(const Zakaz& other) const
	{
		return m_id == other.m_id;
	}

	friend std::ostream& operator<<(std::ostream& out, const Zakaz& z);
};
