#pragma once

#include "CityTypes.hpp"
#include <memory>
#include <string_view>

class Zakaz;

class IExpressCapable
{
public:
	virtual ~IExpressCapable() = default;
	virtual std::shared_ptr<Zakaz> MakeExpressZakaz(double weight,
		std::string_view composition = "Express order") = 0;
	virtual std::shared_ptr<Zakaz> MakeExpressZakaz(Point address, double weight,
		std::string_view composition = "Express order") = 0;
};
