#pragma once

#include <cstdint>
#include <string>

namespace sw::core
{
	struct EventUnitSpawned
	{
		uint32_t unitId{};
		std::string unitType{};
		uint32_t x{};
		uint32_t y{};
	};
}
