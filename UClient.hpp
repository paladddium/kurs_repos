#pragma once

#include "BaseClient.hpp"
#include "IExpressCapable.hpp"
#include "IMakeZakaz.hpp"

class UClient final : public BaseClient, public IMakeZakaz, public IExpressCapable
{
public:
	static constexpr std::size_t MAX_ORDERS{ 4 };

	UClient(std::string_view name, District district, Point address);

	std::shared_ptr<Zakaz> MakeZakaz(double weight, bool isSpecial = false,
		std::string_view composition = "Corporate order") override;
	std::shared_ptr<Zakaz> MakeZakaz(Point address, double weight,
		bool isSpecial = false, std::string_view composition = "Corporate order") override;

	std::shared_ptr<Zakaz> MakeExpressZakaz(double weight,
		std::string_view composition = "Express order") override;
	std::shared_ptr<Zakaz> MakeExpressZakaz(Point address, double weight,
		std::string_view composition = "Express order") override;

	[[nodiscard]] std::size_t GetMaxOrders() const override { return MAX_ORDERS; }
	[[nodiscard]] std::unique_ptr<BaseClient> Clone() const override;
	[[nodiscard]] std::string About() const override;
};
