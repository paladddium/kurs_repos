#pragma once

#include "CityTypes.hpp"
#include <memory>
#include <string_view>

class Zakaz;

class IMakeZakaz
{
public:
	virtual ~IMakeZakaz() = default;
	virtual std::shared_ptr<Zakaz> MakeZakaz(double weight, bool isSpecial = false,
		std::string_view composition = "Standard order") = 0;
	virtual std::shared_ptr<Zakaz> MakeZakaz(Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order") = 0;
};
