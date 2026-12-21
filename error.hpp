#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

class NoNewOrdersAvailable : public std::runtime_error
{
public:
	explicit NoNewOrdersAvailable(std::string_view name)
		: std::runtime_error{ "Client reached active orders limit: " + std::string(name) }
	{}
};

class ClientHasActiveOrdersError : public std::runtime_error
{
public:
	explicit ClientHasActiveOrdersError(std::string_view name)
		: std::runtime_error{ "Client cannot go offline with active orders: " + std::string(name) }
	{}
};

class ExpressOrderNotAllowedError : public std::logic_error
{
public:
	explicit ExpressOrderNotAllowedError(std::string_view name)
		: std::logic_error{ "Only corporate clients can place express orders: " + std::string(name) }
	{}
};

class RoadRuleViolationError : public std::runtime_error
{
public:
	explicit RoadRuleViolationError(std::string_view msg)
		: std::runtime_error{ std::string(msg) }
	{}
};

class NoRouteAvailableError : public std::runtime_error
{
public:
	explicit NoRouteAvailableError(std::string_view msg)
		: std::runtime_error{ std::string(msg) }
	{}
};

class CourierHasActiveOrdersError : public std::runtime_error
{
public:
	explicit CourierHasActiveOrdersError(std::string_view name)
		: std::runtime_error{ "Courier cannot go offline with active orders: " + std::string(name) }
	{}
};

class CourierDeclineNotAllowedError : public std::logic_error
{
public:
	explicit CourierDeclineNotAllowedError(std::string_view name)
		: std::logic_error{ "Foot/bike courier cannot decline an assigned order: " + std::string(name) }
	{}
};
