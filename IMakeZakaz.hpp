#pragma once

#include <memory>

class Zakaz;

class IMakeZakaz
{
public:
	virtual ~IMakeZakaz() = default;
	virtual std::shared_ptr<Zakaz> MakeZakaz(int weight, bool isSpecial = false) = 0;
};
