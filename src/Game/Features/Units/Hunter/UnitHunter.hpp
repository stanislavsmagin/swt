#pragma once

#include "Game/Core/Units/Unit.hpp"

#include <cstdint>

namespace sw::features
{
	struct HunterParams
	{
		std::uint32_t hp{};
		std::uint32_t agility{};
		std::uint32_t strength{};
		std::uint32_t range{};
		std::uint32_t chance{};
		std::uint32_t poison{};
	};

	core::UnitSpec makeHunter(const HunterParams& params);
}
