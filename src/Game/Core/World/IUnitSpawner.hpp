#pragma once

#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Units/Unit.hpp"

namespace sw::core
{
	class IUnitSpawner
	{
	public:
		virtual ~IUnitSpawner() = default;

		virtual void spawnUnit(UnitId id, Position position, UnitSpec spec) = 0;
	};
}
