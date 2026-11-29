#pragma once

#include "Game/Core/Units/Unit.hpp"

#include <cstdint>

namespace sw::features
{
	struct SwordsmanParams
	{
		std::uint32_t hp{};
		std::uint32_t strength{};
		std::uint32_t chance{};
		std::uint32_t rending{};
	};

	core::UnitSpec makeSwordsman(const SwordsmanParams& params);
}
