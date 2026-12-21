#pragma once

#include "BaseCourier.hpp"

class FootBikeCourier final : public BaseCourier
{
public:
	static constexpr std::size_t MAX_ORDERS{ 2 };
	static constexpr int RATE_PER_KM{ 10 };

	FootBikeCourier(std::string_view name, TransportType transport,
		District district, Point startPosition,
		std::function<bool(const Zakaz&)> policy = nullptr);

	[[nodiscard]] std::size_t GetMaxOrders() const override { return MAX_ORDERS; }
	[[nodiscard]] int GetRatePerKm() const override { return RATE_PER_KM; }
	[[nodiscard]] bool CanTakeSpecialOrders() const override { return false; }
	[[nodiscard]] bool CanDeclineOrders() const override { return false; }
	[[nodiscard]] std::string About() const override;
};
