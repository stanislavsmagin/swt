#pragma once

#include <cstdint>

namespace sw::core
{
	struct EventMarchEnded
	{
		uint32_t unitId{};
		uint32_t x{};
		uint32_t y{};
	};
}
