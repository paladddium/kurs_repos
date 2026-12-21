#pragma once

#include <random>
#include <string>
#include <vector>

class DeliverySystem;

class EventGenerator
{
private:
	std::mt19937 m_rng{};
	int m_lastOrderId{ 0 };

	[[nodiscard]] double GenerateRandomWeight();
	[[nodiscard]] bool GenerateRandomSpecial();
	[[nodiscard]] int ResolveOrderId(const std::string& token) const;

public:
	EventGenerator();
	explicit EventGenerator(unsigned int seed);

	bool RunFile(const std::string& filePath, DeliverySystem& system);
	void RunLines(const std::vector<std::string>& lines, DeliverySystem& system);
	void ProcessLine(const std::string& line, DeliverySystem& system);

	static void PrintObserverReport(const DeliverySystem& system);
};
