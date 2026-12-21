#pragma once

#include "BaseCourier.hpp"

class MotoAutoCourier final : public BaseCourier
{
public:
	static constexpr std::size_t MAX_ORDERS{ 3 };
	static constexpr int RATE_PER_KM{ 30 };

	MotoAutoCourier(std::string_view name, TransportType transport,
		District district, Point startPosition,
		std::function<bool(const Zakaz&)> policy = nullptr);

	[[nodiscard]] std::size_t GetMaxOrders() const override { return MAX_ORDERS; }
	[[nodiscard]] int GetRatePerKm() const override { return RATE_PER_KM; }
	[[nodiscard]] bool CanTakeSpecialOrders() const override { return true; }
	[[nodiscard]] bool CanDeclineOrders() const override { return true; }
	[[nodiscard]] std::string About() const override;
};
