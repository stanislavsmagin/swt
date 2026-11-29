#pragma once

#include <cstdint>
#include <string>

namespace sw::core
{
	struct EventEffectApplied
	{
		uint32_t unitId{};
		uint32_t sourceUnitId{};
		std::string effect{};
		uint32_t duration{};
	};
}
