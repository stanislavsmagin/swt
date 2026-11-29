#pragma once

#include <cstdint>

namespace sw::core
{
	struct EventMarchStarted
	{
		uint32_t unitId{};
		uint32_t x{};
		uint32_t y{};
		uint32_t targetX{};
		uint32_t targetY{};
	};
}
