#pragma once

#include <memory>

class Zakaz;

class IDeclinable
{
public:
	virtual ~IDeclinable() = default;
	virtual std::shared_ptr<Zakaz> DeclineOrder(int orderId) = 0;
};
