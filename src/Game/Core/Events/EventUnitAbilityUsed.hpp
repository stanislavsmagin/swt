#pragma once

#include <cstdint>
#include <string>

namespace sw::core
{
	struct EventUnitAbilityUsed
	{
		uint32_t abilityUnitId{};
		std::string abilityName{};
	};
}
