#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

class Zakaz;

class IAbility
{
public:
	virtual ~IAbility() = default;
	[[nodiscard]] virtual bool CanDeliver(const Zakaz& order) const = 0;
};

class AbilityBicycle final : public IAbility
{
public:
	[[nodiscard]] bool CanDeliver(const Zakaz& order) const override;
};

class AbilityCar final : public IAbility
{
public:
	[[nodiscard]] bool CanDeliver(const Zakaz& order) const override;
};

class Kurier
{
public:
	static constexpr std::size_t MAX_LIMIT{ 3 };

private:
	std::string m_name{};
	std::unique_ptr<IAbility> m_ability{};
	std::function<bool(const Zakaz&)> m_abilityPolicy{};
	std::array<std::weak_ptr<Zakaz>, MAX_LIMIT> m_orders{};
	std::size_t m_activeCount{ 0 };

public:
	Kurier(std::string_view name, std::unique_ptr<IAbility> ability,
		std::function<bool(const Zakaz&)> policy = nullptr);

	void SetAbilityPolicy(std::function<bool(const Zakaz&)> policy);
	[[nodiscard]] bool CanDeliver(const Zakaz& order) const;
	bool TakeOrder(const std::shared_ptr<Zakaz>& order);
	void PrintOrders() const;
	[[nodiscard]] std::string_view GetName() const { return m_name; }
};
