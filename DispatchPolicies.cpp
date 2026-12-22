#include "DispatchPolicies.hpp"
#include "BaseCourier.hpp"
#include "CityMap.hpp"
#include "error.hpp"
#include "zakaz.hpp"
#include <limits>

BaseCourier* TransportPriorityDispatchPolicy::SelectCourier(
	const std::vector<std::unique_ptr<BaseCourier>>& couriers,
	const Zakaz& order,
	const CityMap& map,
	const BaseCourier* excludedCourier) const
{
	BaseCourier* best = nullptr;
	int bestPriority = -1;
	int bestDistance = std::numeric_limits<int>::max();

	for (const auto& courier : couriers)
	{
		if (!courier || courier.get() == excludedCourier || !courier->CanTakeOrder(order))
		{
			continue;
		}

		try
		{
			const int dist = map.FindShortestDistance(
				courier->GetPosition(), order.GetAddress(), order.GetDistrict());
			const int priority = courier->GetPriority();

			if (priority > bestPriority || (priority == bestPriority && dist < bestDistance))
			{
				best = courier.get();
				bestPriority = priority;
				bestDistance = dist;
			}
		}
		catch (const NoRouteAvailableError&)
		{
			continue;
		}
	}

	return best;
}

BaseCourier* NearestCourierDispatchPolicy::SelectCourier(
	const std::vector<std::unique_ptr<BaseCourier>>& couriers,
	const Zakaz& order,
	const CityMap& map,
	const BaseCourier* excludedCourier) const
{
	BaseCourier* best = nullptr;
	int bestDistance = std::numeric_limits<int>::max();
	int bestPriority = -1;

	for (const auto& courier : couriers)
	{
		if (!courier || courier.get() == excludedCourier || !courier->CanTakeOrder(order))
		{
			continue;
		}

		try
		{
			const int dist = map.FindShortestDistance(
				courier->GetPosition(), order.GetAddress(), order.GetDistrict());
			const int priority = courier->GetPriority();

			if (dist < bestDistance || (dist == bestDistance && priority > bestPriority))
			{
				best = courier.get();
				bestDistance = dist;
				bestPriority = priority;
			}
		}
		catch (const NoRouteAvailableError&)
		{
			continue;
		}
	}

	return best;
}
