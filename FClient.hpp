#pragma once

#include "BaseClient.hpp"
#include "IMakeZakaz.hpp"

class FClient final : public BaseClient, public IMakeZakaz
{
public:
	static constexpr std::size_t MAX_ORDERS{ 2 };

	explicit FClient(std::string_view name);

	std::shared_ptr<Zakaz> MakeZakaz(int weight, bool isSpecial = false) override;
	[[nodiscard]] std::size_t GetMaxOrders() const override { return MAX_ORDERS; }
	[[nodiscard]] std::unique_ptr<BaseClient> Clone() const override;
	[[nodiscard]] std::string About() const override;
};
