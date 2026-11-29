#pragma once

#include "Game/Core/Common/BasisPoint.hpp"

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>

namespace sw::core
{
	class Random
	{
	private:
		std::mt19937 _engine;

	public:
		explicit Random(const std::uint32_t seed) :
				_engine(seed)
		{}

		// [from; to]
		std::size_t range(const std::size_t from, const std::size_t to)
		{
			if (from > to)
			{
				throw std::invalid_argument("Random::get: empty range");
			}
			return std::uniform_int_distribution<std::size_t>(from, to)(_engine);
		}

		bool roll(const BasisPoint chance)
		{
			if (chance.raw() <= 0)
			{
				return false;
			}
			const auto value = range(0, static_cast<std::size_t>(BasisPoint::Scale - 1));
			return static_cast<std::int64_t>(value) < chance.raw();
		}
	};
}
