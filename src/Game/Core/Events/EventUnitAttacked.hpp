#pragma once

#include <cstdint>

namespace sw::core
{
	struct EventUnitAttacked
	{
		uint32_t attackerUnitId{};
		uint32_t targetUnitId{};
		uint32_t damage{};
		uint32_t targetHp{};
	};
}
