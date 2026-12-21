#pragma once

#include <random>
#include <string>

class DeliverySystem;

struct GeneratorConfig
{
	int steps{ 35 };
	int initialClients{ 4 };
	int initialCouriers{ 4 };
	unsigned int seed{ 0 };

	int weightClient{ 15 };
	int weightCourier{ 15 };
	int weightOrder{ 35 };
	int weightDelivery{ 25 };
	int weightRoad{ 10 };

	double expressChance{ 0.35 };
	double declineChance{ 0.25 };

	std::string rewardPolicy{ "standard" };
	std::string dispatchPolicy{ "priority" };
};

class EventGenerator
{
private:
	GeneratorConfig m_config{};
	std::mt19937 m_rng{};
	int m_clientCounter{ 0 };
	int m_courierCounter{ 0 };

	void SpawnRandomClient(DeliverySystem& system);
	void SpawnRandomCourier(DeliverySystem& system);

	void TriggerClientEvent(DeliverySystem& system);
	void TriggerCourierEvent(DeliverySystem& system);
	void TriggerOrderEvent(DeliverySystem& system);
	void TriggerDeliveryEvent(DeliverySystem& system);
	void TriggerRoadEvent(DeliverySystem& system);

	[[nodiscard]] int RandomInt(int minVal, int maxVal);
	[[nodiscard]] double RandomWeight();

public:
	explicit EventGenerator(GeneratorConfig config = {});

	[[nodiscard]] static GeneratorConfig LoadConfig(const std::string& filePath, bool& loaded);
	void RunSimulation(DeliverySystem& system);

	static void PrintObserverReport(const DeliverySystem& system);
};
