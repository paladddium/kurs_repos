#pragma once

#include <concepts>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

[[nodiscard]] constexpr double CalcCost(Numeric auto cost, Numeric auto coeff)
{
	return static_cast<double>(cost) * static_cast<double>(coeff);
}
