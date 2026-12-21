#pragma once

#include <memory>
#include <string_view>
#include <vector>

class BaseCourier;
class CityMap;
class Zakaz;

class IDispatchPolicy
{
public:
	virtual ~IDispatchPolicy() = default;

	[[nodiscard]] virtual std::string_view GetName() const = 0;
	[[nodiscard]] virtual BaseCourier* SelectCourier(
		const std::vector<std::unique_ptr<BaseCourier>>& couriers,
		const Zakaz& order,
		const CityMap& map,
		const BaseCourier* excludedCourier = nullptr) const = 0;
};
