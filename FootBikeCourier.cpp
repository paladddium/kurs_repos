#include "FootBikeCourier.hpp"
#include <stdexcept>
#include <utility>

FootBikeCourier::FootBikeCourier(std::string_view name, TransportType transport,
	District district, Point startPosition,
	std::function<bool(const Zakaz&)> policy)
	: BaseCourier{ name, transport, district, startPosition, std::move(policy) }
{
	if (transport != TransportType::Foot && transport != TransportType::Bicycle)
	{
		throw std::invalid_argument{ "FootBikeCourier only supports Foot or Bicycle transport" };
	}
}

std::string FootBikeCourier::About() const
{
	return "Courier '" + std::string(GetName()) + "' (" + std::string(ToString(GetTransport()))
		+ ", " + std::string(ToString(GetDistrict()))
		+ ", active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS)
		+ ", rate=" + std::to_string(RATE_PER_KM) + " rub/km)";
}
