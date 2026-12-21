#include "UClient.hpp"
#include "zakaz.hpp"

UClient::UClient(std::string_view name, District district, Point address)
	: BaseClient{ name, district, address }
{}

std::shared_ptr<Zakaz> UClient::MakeZakaz(double weight, bool isSpecial, std::string_view composition)
{
	return MakeZakaz(GetAddress(), weight, isSpecial, composition);
}

std::shared_ptr<Zakaz> UClient::MakeZakaz(Point address, double weight,
	bool isSpecial, std::string_view composition)
{
	CheckCanPlaceOrder();
	auto order = std::make_shared<Zakaz>(GetDistrict(), address, weight, isSpecial, composition);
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
		+ "' [" + std::string(ToString(GetDistrict()))
		+ "] (active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS) + ")";
}
