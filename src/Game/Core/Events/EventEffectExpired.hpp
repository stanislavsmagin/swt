#pragma once

#include <cstdint>
#include <string>

namespace sw::core
{
	struct EventEffectExpired
	{
		uint32_t unitId{};
		std::string effect{};
	};
}
