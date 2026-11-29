#pragma once

#include "Game/Core/World/IUnitSpawner.hpp"
#include "Game/Features/Units/Swordsman/UnitSwordsman.hpp"
#include "IO/Commands/SpawnSwordsman.hpp"
#include "IO/System/CommandParser.hpp"

namespace sw::app
{
	inline void bindSpawnSwordsman(io::CommandParser& parser, core::IUnitSpawner& spawner)
	{
		parser.add<io::SpawnSwordsman>(
				[&spawner](const io::SpawnSwordsman& command)
				{
					spawner.spawnUnit(
							command.unitId,
							core::Position{.x = command.x, .y = command.y},
							features::makeSwordsman({
									.hp = command.hp,
									.strength = command.strength,
									.chance = command.chance,
									.rending = command.rending,
							}));
				});
	}
}
