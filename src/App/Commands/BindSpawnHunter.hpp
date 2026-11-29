#pragma once

#include "Game/Core/World/IUnitSpawner.hpp"
#include "Game/Features/Units/Hunter/UnitHunter.hpp"
#include "IO/Commands/SpawnHunter.hpp"
#include "IO/System/CommandParser.hpp"

namespace sw::app
{
	inline void bindSpawnHunter(io::CommandParser& parser, core::IUnitSpawner& spawner)
	{
		parser.add<io::SpawnHunter>(
				[&spawner](const io::SpawnHunter& command)
				{
					spawner.spawnUnit(
							command.unitId,
							core::Position{.x = command.x, .y = command.y},
							features::makeHunter(
									{.hp = command.hp,
									 .agility = command.agility,
									 .strength = command.strength,
									 .range = command.range,
									 .chance = command.chance,
									 .poison = command.poison}));
				});
	}
}
