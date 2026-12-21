#include "MotoAutoCourier.hpp"
#include <stdexcept>
#include <utility>

MotoAutoCourier::MotoAutoCourier(std::string_view name, TransportType transport,
	District district, Point startPosition,
	std::function<bool(const Zakaz&)> policy)
	: BaseCourier{ name, transport, district, startPosition, std::move(policy) }
{
	if (transport != TransportType::Moto && transport != TransportType::Auto)
	{
		throw std::invalid_argument{ "MotoAutoCourier only supports Moto or Auto transport" };
	}
}

std::shared_ptr<Zakaz> MotoAutoCourier::DeclineOrder(int orderId)
{
	return ReleaseOrder(orderId);
}

std::string MotoAutoCourier::About() const
{
	return "Courier '" + std::string(GetName()) + "' (" + std::string(ToString(GetTransport()))
		+ ", " + std::string(ToString(GetDistrict()))
		+ ", active: " + std::to_string(GetActiveOrderCount())
		+ "/" + std::to_string(MAX_ORDERS)
		+ ", rate=" + std::to_string(RATE_PER_KM) + " rub/km)";
}
