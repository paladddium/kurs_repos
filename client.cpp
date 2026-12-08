#include "client.hpp"
#include <iostream>
#include "error.hpp"
#include <string>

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
	: m_activeCount{other.m_activeCount}
	, m_name{other.m_name}
{
	for (int i = 0; i < MAX_LIMIT; ++i)
	{
		m_zList[i] = other.m_zList[i];
	}
	cout << "BaseClient constructor, copy\n";
}

BaseClient::BaseClient(BaseClient&& other) noexcept
{
	m_activeCount = move(other.m_activeCount);
	other.m_activeCount = 0;
	m_name = move(other.m_name);
	for (int i = 0; i < MAX_LIMIT; ++i)
	{
		m_zList[i] = move(other.m_zList[i]);
	}
	cout << "BaseClient constructor, move\n";
}

BaseClient& BaseClient::operator=(const BaseClient& other)
{
	if (this == &other)
	{
		return *this;
	}
	m_activeCount = other.m_activeCount;
	m_name = other.m_name;
	for (int i = 0; i < MAX_LIMIT; ++i)
	{
		m_zList[i] = other.m_zList[i];
	}
	cout << "BaseClient operator, copy\n";
	return *this;
}

BaseClient& BaseClient:: operator=(BaseClient&& other) noexcept
{
	if (this == &other)
	{
		return *this;
	}
	m_activeCount = move(other.m_activeCount);
	other.m_activeCount = 0;
	m_name = move(other.m_name);
	for (int i = 0; i < MAX_LIMIT; ++i)
	{
		m_zList[i] = move(other.m_zList[i]);
	}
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
	if (m_activeCount < MAX_LIMIT)
	{
		return true;
	}
	else
	{
		throw NoNewOrdersAvailable(m_name);
	}
}

int BaseClient::GetActiveCount() const
{
	return m_activeCount;
}

std::string_view BaseClient::GetName() const
{
	return m_name;
}

void BaseClient::AddActiveCount()
{
	if (CheckAbility())
	{
		m_activeCount++;
	}
}

string BaseClient::About() const
{
	return "This is BaseClient about\n";
}

void BaseClient::ZList() const
{
	for (int i = 0; i < m_activeCount; i++)
	{
		cout << "Client: " << this->GetName() << " has: #" << m_zList[i]->getID() << " zakaz\n";
	}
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
	int x = GetActiveCount();
	m_zList[x] = make_shared<Zakaz>(0);
	m_zList[x]->FormZakaz(how);
	AddActiveCount();
	return m_zList[x];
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
	for (int i = 0; i < MAX_LIMIT; i++)
	{
		if (other.m_zList[i] != nullptr)
		{
			m_zList[i] = std::make_shared<Zakaz>(*other.m_zList[i]);
		}
	}
}
UClient::UClient(UClient&& other) noexcept
	: BaseClient{ move(other) }
{
	cout << "UClient constructor, move\n";
}
UClient& UClient::operator=(const UClient& other)
{
	BaseClient::operator=(other);
	cout << "UClient operator, copy\n";
	if (this == &other)
	{
		return *this;
	}
	else
	{
		for (int i = 0; i < MAX_LIMIT; i++)
		{
			if (other.m_zList[i] != nullptr)
			{
				m_zList[i] = std::make_shared<Zakaz>(*other.m_zList[i]);
			}
		}
		return *this;
	}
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
	int x = GetActiveCount();
	m_zList[x] = make_shared<Zakaz>(0);
	m_zList[x]->FormZakaz(how);
	AddActiveCount();
	return m_zList[x];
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