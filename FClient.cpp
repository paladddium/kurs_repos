#include "FClient.hpp"
#include "error.hpp"
#include "zakaz.hpp"

FClient::FClient(std::string_view name)
	: BaseClient{ name }
{}

std::shared_ptr<Zakaz> FClient::MakeZakaz(int weight, bool isSpecial)
{
	if (isSpecial)
	{
		throw ExpressOrderNotAllowedError{ GetName() };
	}
	CheckCanPlaceOrder();
	auto order = std::make_shared<Zakaz>(weight, false);
	AddOrder(order);
	return order;
}

std::unique_ptr<BaseClient> FClient::Clone() const
{
	return std::make_unique<FClient>(*this);
}

std::string FClient::About() const
{
	return "Individual client '" + std::string(GetName())
		+ "' (active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS) + ")";
}
