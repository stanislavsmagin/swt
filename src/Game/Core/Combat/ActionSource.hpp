#pragma once

#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Stats/Stats.hpp"

namespace sw::core
{
	struct ActionSource
	{
		UnitId unitId{};
		Stats stats;
	};
}
