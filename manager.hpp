#pragma once
#include <concepts>
#include <vector>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include "client.hpp"

template <typename T>
	requires std::derived_from<T, IMakeZakaz>

class Manager
{
private:
	std::string m_title{};
	std::vector<std::unique_ptr<T>> m_clients{};

public:
	explicit Manager(std::string_view title)
		: m_title{ title }
	{}

	void Add(std::unique_ptr<T> client)
	{
		m_clients.push_back(std::move(client));
	}

	[[nodiscard]] std::size_t Size() const
	{
		return m_clients.size();
	}

	T& operator[](std::size_t index)
	{
		return *m_clients.at(index);
	}

	void MassMakeZakaz(bool isSpecial = false)
	{
		for (const auto& client : m_clients)
		{
			client->MakeZakaz(isSpecial);
		}
	}

	std::vector<std::unique_ptr<T>> ReleaseAll()
	{
		return std::exchange(m_clients, {});
	}

	template <typename U>
		requires std::derived_from<U, T>
	void TakeAll(Manager<U>& other)
	{
		for (auto& client : other.ReleaseAll())
		{
			m_clients.push_back(std::move(client));
		}
	}
};
