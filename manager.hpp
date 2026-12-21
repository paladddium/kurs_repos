#pragma once

#include "IMakeZakaz.hpp"
#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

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

	[[nodiscard]] std::size_t Size() const { return m_clients.size(); }
	[[nodiscard]] std::string_view GetTitle() const { return m_title; }

	T& operator[](std::size_t index)
	{
		return *m_clients.at(index);
	}

	void MassMakeZakaz(double weight = 1.0, bool isSpecial = false)
	{
		for (const auto& client : m_clients)
		{
			client->MakeZakaz(weight, isSpecial);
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
