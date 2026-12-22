#pragma once

#include "BaseClient.hpp"
#include "IMakeZakaz.hpp"

class FClient final : public BaseClient, public IMakeZakaz
{
public:
	static constexpr std::size_t MAX_ORDERS{ 2 };

	FClient(std::string_view name, District district, Point address);

	std::shared_ptr<Zakaz> MakeZakaz(double weight, bool isSpecial = false,
		std::string_view composition = "Standard order") override;
	std::shared_ptr<Zakaz> MakeZakaz(Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Standard order") override;

	[[nodiscard]] std::size_t GetMaxOrders() const override { return MAX_ORDERS; }
	[[nodiscard]] std::unique_ptr<BaseClient> Clone() const override;
	[[nodiscard]] std::string About() const override;
};
