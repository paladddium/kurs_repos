#pragma once

#include "IDispatchPolicy.hpp"

class TransportPriorityDispatchPolicy final : public IDispatchPolicy
{
public:
	[[nodiscard]] std::string_view GetName() const override { return "TransportPriorityDispatchPolicy"; }
	[[nodiscard]] BaseCourier* SelectCourier(
		const std::vector<std::unique_ptr<BaseCourier>>& couriers,
		const Zakaz& order,
		const CityMap& map,
		const BaseCourier* excludedCourier = nullptr) const override;
};

class NearestCourierDispatchPolicy final : public IDispatchPolicy
{
public:
	[[nodiscard]] std::string_view GetName() const override { return "NearestCourierDispatchPolicy"; }
	[[nodiscard]] BaseCourier* SelectCourier(
		const std::vector<std::unique_ptr<BaseCourier>>& couriers,
		const Zakaz& order,
		const CityMap& map,
		const BaseCourier* excludedCourier = nullptr) const override;
};
