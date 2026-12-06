#pragma once
#include <string>
#include <string_view>
#include <memory>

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
		std::weak_ptr<Zakaz> m_zList[m_limit];
		std::string m_name;

	public:
		Kurier(std::string_view, std::unique_ptr<IAbility>);
		~Kurier() noexcept;
		void getZakaz(std::shared_ptr<Zakaz>);
		void checkZakaz() const;
		void CheckAbility(Zakaz&);
};