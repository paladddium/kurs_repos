#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <functional>
#include <array>

class Zakaz;

class IAbility
{
public:
	virtual ~IAbility() = default;
	virtual bool Ability() = 0;
};

class AbilityBicycle : public IAbility
{
public:
	bool Ability() override;
};

class AbilityCar : public IAbility
{
public:
	bool Ability() override;
};

class Kurier
{
private:
	static constexpr int m_limit = 2;
	int m_activeCount = 0;
	std::unique_ptr<IAbility> m_ability;
	// 6. std::function в поле для гибкого задания поведения лямбдой
	std::function<bool(const Zakaz&)> m_abilityPolicy;
	std::array<std::weak_ptr<Zakaz>, m_limit> m_zList{};
	std::string m_name;

public:
	Kurier(std::string_view name, std::unique_ptr<IAbility> ability,
		std::function<bool(const Zakaz&)> policy = nullptr);
	~Kurier() noexcept;

	void SetAbilityPolicy(std::function<bool(const Zakaz&)> policy);
	void getZakaz(std::shared_ptr<Zakaz>);
	void checkZakaz() const;
	void CheckAbility(Zakaz&);
};
