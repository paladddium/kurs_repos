#pragma once
#include <string>
#include <string_view>
#include <memory>
#include "Zakaz.hpp"
#include <iostream>

class IMakeZakaz
{
	public:
		virtual ~IMakeZakaz() = default;

		virtual std::shared_ptr<Zakaz> MakeZakaz(bool how = false) = 0;
};

class BaseClient
{
	private:
		int m_activeCount{ 0 };
		std::string m_name{};

	protected:
		static constexpr int MAX_LIMIT{ 2 };
		std::shared_ptr<Zakaz> m_zList[MAX_LIMIT]{};
		bool CheckAbility() const;
		int GetActiveCount() const;
		void AddActiveCount();
		
	public:
		BaseClient();
		BaseClient(std::string_view);
		BaseClient(const BaseClient&);
		BaseClient(BaseClient&&) noexcept;
		BaseClient& operator=(const BaseClient&);
		BaseClient& operator=(BaseClient&&) noexcept;
		virtual ~BaseClient() noexcept;
		virtual std::unique_ptr<BaseClient> Clone() const = 0;
		virtual std::string About() const;
		std::string_view GetName() const;
		void ZList() const;
		virtual void Connection1();
		void Connection2();
};

std::ostream& operator<<(std::ostream& out, const BaseClient& client);

class FClient : public BaseClient, public IMakeZakaz
{
	public:
		FClient();
		FClient(std::string_view);
		FClient(const FClient&);
		FClient(FClient&&) noexcept;
		FClient& operator=(const FClient&);
		FClient& operator=(FClient&&) noexcept;
		~FClient() noexcept override;
		std::shared_ptr<Zakaz> MakeZakaz(bool how = false) override;
		std::unique_ptr<BaseClient> Clone() const override;
		std::string About() const override;
		void Connection1() override;
		void Connection2();
};

class UClient : public BaseClient, public IMakeZakaz
{
	public:
		UClient();
		UClient(std::string_view);
		UClient(const UClient&);
		UClient(UClient&&) noexcept;
		UClient& operator=(const UClient&);
		UClient& operator=(UClient&&) noexcept;
		~UClient() noexcept override;
		std::shared_ptr<Zakaz> MakeZakaz(bool how = false) override;
		std::unique_ptr<BaseClient> Clone() const override;
		std::string About() const override;
};

class GuestClient : public BaseClient
{
	public:
		GuestClient(std::string_view);
		std::unique_ptr<BaseClient> Clone() const override;
};