#pragma once

#include "Game/Core/Common/BasisPoint.hpp"
#include "Game/Core/Stats/StatName.hpp"

#include <algorithm>
#include <initializer_list>
#include <utility>
#include <vector>

namespace sw::core
{
	class Stats
	{
	private:
		std::vector<std::pair<StatName, BasisPoint>> _values;

	public:
		Stats() = default;

		Stats(const std::initializer_list<std::pair<StatName, BasisPoint>> values)
		{
			for (const auto& [stat, value] : values)
			{
				add(stat, value);
			}
		}

		BasisPoint get(const StatName stat) const
		{
			const auto it = std::find_if(
					_values.begin(), _values.end(), [stat](const auto& entry) { return entry.first == stat; });
			return it != _values.end() ? it->second : BasisPoint{};
		}

		void add(const StatName stat, const BasisPoint value)
		{
			const auto it = std::find_if(
					_values.begin(), _values.end(), [stat](const auto& entry) { return entry.first == stat; });
			if (it != _values.end())
			{
				it->second += value;
				return;
			}
			_values.emplace_back(stat, value);
		}

		Stats& operator+=(const Stats& other)
		{
			for (const auto& [stat, value] : other._values)
			{
				add(stat, value);
			}
			return *this;
		}

		Stats& operator-=(const Stats& other)
		{
			for (const auto& [stat, value] : other._values)
			{
				add(stat, -value);
			}
			return *this;
		}
	};
}
