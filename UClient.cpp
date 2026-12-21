#include "UClient.hpp"
#include "zakaz.hpp"

UClient::UClient(std::string_view name)
	: BaseClient{ name }
{}

std::shared_ptr<Zakaz> UClient::MakeZakaz(int weight, bool isSpecial)
{
	CheckCanPlaceOrder();
	auto order = std::make_shared<Zakaz>(weight, isSpecial);
	AddOrder(order);
	return order;
}

std::unique_ptr<BaseClient> UClient::Clone() const
{
	return std::make_unique<UClient>(*this);
}

std::string UClient::About() const
{
	return "Corporate client '" + std::string(GetName())
		+ "' (active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS) + ")";
}
