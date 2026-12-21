#pragma once

#include "IRewardPolicy.hpp"

class StandardRewardPolicy final : public IRewardPolicy
{
public:
	[[nodiscard]] std::string_view GetName() const override { return "StandardRewardPolicy"; }
	[[nodiscard]] Cost CalculateReward(
		const BaseCourier& courier,
		const Zakaz& order,
		int distanceKm,
		const DemandZone& zone) const override;
};

class ExpressBonusRewardPolicy final : public IRewardPolicy
{
private:
	Cost m_expressBonus{ 100, 0 };

public:
	explicit ExpressBonusRewardPolicy(Cost expressBonus = Cost{ 100, 0 });

	[[nodiscard]] std::string_view GetName() const override { return "ExpressBonusRewardPolicy"; }
	[[nodiscard]] Cost CalculateReward(
		const BaseCourier& courier,
		const Zakaz& order,
		int distanceKm,
		const DemandZone& zone) const override;
};
