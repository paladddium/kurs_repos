#include "FClient.hpp"
#include "error.hpp"
#include "zakaz.hpp"

FClient::FClient(std::string_view name, District district, Point address)
	: BaseClient{ name, district, address }
{}

std::shared_ptr<Zakaz> FClient::MakeZakaz(double weight, bool isSpecial, std::string_view composition)
{
	return MakeZakaz(GetAddress(), weight, isSpecial, composition);
}

std::shared_ptr<Zakaz> FClient::MakeZakaz(Point address, double weight,
	bool isSpecial, std::string_view composition)
{
	if (isSpecial)
	{
		throw ExpressOrderNotAllowedError{ GetName() };
	}
	CheckCanPlaceOrder();
	auto order = std::make_shared<Zakaz>(GetDistrict(), address, weight, false, composition);
	order->SetPaymentMethod(CardPayment{ Cost{}, "4421" });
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
		+ "' [" + std::string(ToString(GetDistrict()))
		+ "] (active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS) + ")";
}
