#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

class NoNewOrdersAvailable : public std::runtime_error
{
public:
	explicit NoNewOrdersAvailable(std::string_view name)
		: std::runtime_error{ "Cant order more zakazes by client: "
		+ std::string(name) }
	{}
};