#pragma once

#include "rubles.hpp"
#include <string_view>

class BaseCourier;
class DemandZone;
class Zakaz;

class IRewardPolicy
{
public:
	virtual ~IRewardPolicy() = default;

	[[nodiscard]] virtual std::string_view GetName() const = 0;
	[[nodiscard]] virtual Cost CalculateReward(
		const BaseCourier& courier,
		const Zakaz& order,
		int distanceKm,
		const DemandZone& zone) const = 0;
};
