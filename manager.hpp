#pragma once

#include <algorithm>
#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

template <typename T>
concept NamedEntity = requires(const T& entity) {
	{ entity.GetName() } -> std::convertible_to<std::string_view>;
};

template <NamedEntity T>
class Manager
{
private:
	std::string m_title{};
	std::vector<std::unique_ptr<T>> m_items{};

public:
	explicit Manager(std::string_view title)
		: m_title{ title }
	{}

	void Add(std::unique_ptr<T> item)
	{
		if (item)
		{
			m_items.push_back(std::move(item));
		}
	}

	[[nodiscard]] std::size_t Size() const { return m_items.size(); }
	[[nodiscard]] std::string_view GetTitle() const { return m_title; }
	[[nodiscard]] const std::vector<std::unique_ptr<T>>& Items() const { return m_items; }

	T& operator[](std::size_t index)
	{
		return *m_items.at(index);
	}

	[[nodiscard]] T* Find(std::string_view name)
	{
		const auto it = std::ranges::find_if(m_items, [name](const auto& item) {
			return item && item->GetName() == name;
		});
		return it != m_items.end() ? it->get() : nullptr;
	}

	[[nodiscard]] const T* Find(std::string_view name) const
	{
		const auto it = std::ranges::find_if(m_items, [name](const auto& item) {
			return item && item->GetName() == name;
		});
		return it != m_items.end() ? it->get() : nullptr;
	}

	std::vector<std::unique_ptr<T>> ReleaseAll()
	{
		return std::exchange(m_items, {});
	}

	template <NamedEntity U>
		requires std::derived_from<U, T>
	void TakeAll(Manager<U>& other)
	{
		for (auto& item : other.ReleaseAll())
		{
			m_items.push_back(std::move(item));
		}
	}
};
