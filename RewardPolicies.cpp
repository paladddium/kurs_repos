#include "RewardPolicies.hpp"
#include "BaseCourier.hpp"
#include "DemandZone.hpp"
#include "zakaz.hpp"

Cost StandardRewardPolicy::CalculateReward(
	const BaseCourier& courier,
	const Zakaz& order,
	int distanceKm,
	const DemandZone& zone) const
{
	const Cost basePerKm{ courier.GetRatePerKm(), 0 };
	return basePerKm * distanceKm * order.CalcWeightCoeff() * zone.GetCurrentCoeff();
}

ExpressBonusRewardPolicy::ExpressBonusRewardPolicy(Cost expressBonus)
	: m_expressBonus{ expressBonus }
{}

Cost ExpressBonusRewardPolicy::CalculateReward(
	const BaseCourier& courier,
	const Zakaz& order,
	int distanceKm,
	const DemandZone& zone) const
{
	const Cost basePerKm{ courier.GetRatePerKm(), 0 };
	Cost reward = basePerKm * distanceKm * order.CalcWeightCoeff() * zone.GetCurrentCoeff();
	if (order.IsSpecial())
	{
		reward += m_expressBonus;
	}
	return reward;
}
