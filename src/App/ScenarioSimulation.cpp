#include "ScenarioSimulation.hpp"

#include "Commands/BindSpawnHunter.hpp"
#include "Commands/BindSpawnSwordsman.hpp"
#include "Game/Core/World/World.hpp"
#include "IO/Commands/CreateMap.hpp"
#include "IO/Commands/March.hpp"
#include "IO/System/CommandParser.hpp"

namespace sw::app
{
	void ScenarioSimulation::play(std::istream& commands)
	{
		core::World world(_events, _seed);

		io::CommandParser parser;
		parser.add<io::CreateMap>([&world](const io::CreateMap command)
								  { world.createMap({command.width, command.height}); });
		parser.add<io::March>([&world](const io::March command)
							  { world.march(command.unitId, {command.targetX, command.targetY}); });

		bindSpawnSwordsman(parser, world);
		bindSpawnHunter(parser, world);

		parser.parse(commands);

		while (!world.isFinished())
		{
			world.tick();
		}
	}
}
