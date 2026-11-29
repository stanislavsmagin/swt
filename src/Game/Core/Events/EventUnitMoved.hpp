#pragma once

#include <cstdint>

namespace sw::core
{
	struct EventUnitMoved
	{
		uint32_t unitId{};
		uint32_t x{};
		uint32_t y{};
	};
}
