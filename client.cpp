#include "client.hpp"
#include <iostream>
#include "error.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include <iterator>

using namespace std;

BaseClient::BaseClient()
{
	cout << "BaseClient constructor, no parameter\n";
}

BaseClient::BaseClient(std::string_view name)
	: m_name{ name }
{
	cout << "BaseClient constructor, with parameters\n";
	cout << "Client '" << m_name << "' online.\n";
}

BaseClient::BaseClient(const BaseClient& other)
	: m_name{ other.m_name }
	, m_zList{ other.m_zList }
{
	cout << "BaseClient constructor, copy\n";
}

BaseClient::BaseClient(BaseClient&& other) noexcept
	: m_name{ move(other.m_name) }
	, m_zList{ move(other.m_zList) }
{
	cout << "BaseClient constructor, move\n";
}

BaseClient& BaseClient::operator=(const BaseClient& other)
{
	if (this == &other)
	{
		return *this;
	}
	m_name = other.m_name;
	m_zList = other.m_zList;
	cout << "BaseClient operator, copy\n";
	return *this;
}

BaseClient& BaseClient::operator=(BaseClient&& other) noexcept
{
	if (this == &other)
	{
		return *this;
	}
	m_name = move(other.m_name);
	m_zList = move(other.m_zList);
	cout << "BaseClient operator, move\n";
	return *this;
}

BaseClient::~BaseClient() noexcept
{
	cout << "BaseClient destructor\n";
	cout << "Client '" << m_name << "' offline.\n";
}

bool BaseClient::CheckAbility() const
{
	if (m_zList.size() < MAX_LIMIT)
	{
		return true;
	}
	throw NoNewOrdersAvailable(m_name);
}

std::string_view BaseClient::GetName() const
{
	return m_name;
}

string BaseClient::About() const
{
	return "This is BaseClient about\n";
}

void BaseClient::ZList() const
{
	std::ranges::for_each(m_zList, [this](const auto& zakaz) {
		cout << "Client: " << this->GetName() << " has: #" << zakaz->getID() << " zakaz\n";
		});
}

FClient::FClient()
	: BaseClient{}
{
	cout << "FClient constructor, no parameter\n";
}
FClient::FClient(std::string_view name)
	: BaseClient{ name }
{
	cout << "FClient constructor, with parameters\n";
}
FClient::FClient(const FClient& other)
	: BaseClient{ other }
{
	cout << "FClient constructor, copy\n";
}
FClient::FClient(FClient&& other) noexcept
	: BaseClient{ move(other) }
{
	cout << "FClient constructor, move\n";
}
FClient& FClient::operator=(const FClient& other)
{
	BaseClient::operator=(other);
	cout << "FClient operator, copy\n";
	return *this;
}
FClient& FClient::operator=(FClient&& other) noexcept
{
	BaseClient::operator=(move(other));
	cout << "FClient operator, move\n";
	return *this;
}
FClient::~FClient() noexcept
{
	cout << "FClient destructor\n";
}

std::shared_ptr<Zakaz> FClient::MakeZakaz(bool how)
{
	CheckAbility();
	auto zakaz = make_shared<Zakaz>(0);
	zakaz->FormZakaz(how);
	m_zList.push_back(zakaz);
	return zakaz;
}

std::unique_ptr<BaseClient> FClient::Clone() const
{
	cout << "FClient clone\n";
	return std::make_unique<FClient>(*this);
}

string FClient::About() const
{
	return "About: FClient is BaseClient child, no deep copy\n";
}

UClient::UClient()
	: BaseClient{}
{
	cout << "UClient constructor, no parameter\n";
}
UClient::UClient(std::string_view name)
	: BaseClient{ name }
{
	cout << "UClient constructor, with parameters\n";
}
UClient::UClient(const UClient& other)
	: BaseClient{ other }
{
	cout << "UClient constructor, copy\n";
	m_zList.clear();
	std::ranges::transform(other.m_zList, std::back_inserter(m_zList), [](const auto& z) {
		return z ? std::make_shared<Zakaz>(*z) : nullptr;
		});
}
UClient::UClient(UClient&& other) noexcept
	: BaseClient{ move(other) }
{
	cout << "UClient constructor, move\n";
}
UClient& UClient::operator=(const UClient& other)
{
	if (this == &other)
	{
		return *this;
	}
	BaseClient::operator=(other);
	cout << "UClient operator, copy\n";
	m_zList.clear();
	std::ranges::transform(other.m_zList, std::back_inserter(m_zList), [](const auto& z) {
		return z ? std::make_shared<Zakaz>(*z) : nullptr;
		});
	return *this;
}
UClient& UClient::operator=(UClient&& other) noexcept
{
	BaseClient::operator=(move(other));
	cout << "UClient operator, move\n";
	return *this;
}
UClient::~UClient() noexcept
{
	cout << "UClient destructor\n";
}

std::shared_ptr<Zakaz> UClient::MakeZakaz(bool how)
{
	CheckAbility();
	auto zakaz = make_shared<Zakaz>(0);
	zakaz->FormZakaz(how);
	m_zList.push_back(zakaz);
	return zakaz;
}

std::unique_ptr<BaseClient> UClient::Clone() const
{
	cout << "UClient clone\n";
	return std::make_unique<UClient>(*this);
}

string UClient::About() const
{
	return "About: UClient is BaseClient child, it HAS deep copy\n";
}

std::unique_ptr<BaseClient> GuestClient::Clone() const
{
	cout << "GuestClient clone\n";
	return std::make_unique<GuestClient>(*this);
}

GuestClient::GuestClient(std::string_view name)
	: BaseClient{ name }
{
	cout << "GuestClient constructor, with parameters\n";
}

void BaseClient::Connection1()
{
	cout << "(BaseClient) Its LATE CONNECT\n";
}

void BaseClient::Connection2()
{
	cout << "(BaseClient) Its EARLY CONNECT\n";
}

void FClient::Connection1()
{
	cout << "(FClient) Its LATE CONNECT\n";
}

void FClient::Connection2()
{
	cout << "(FClient) Its EARLY CONNECT\n";
}

std::ostream& operator<<(std::ostream& out, const BaseClient& client)
{
	out << client.About();
	return out;
}
