#pragma once

#include "Game/Core/Events/IEventHandler.hpp"

#include <cstdint>
#include <istream>

namespace sw::app
{
	class ScenarioSimulation
	{
	private:
		core::IEventHandler& _events;
		std::uint32_t _seed;

	public:
		ScenarioSimulation(core::IEventHandler& events, const std::uint32_t seed) :
				_events(events),
				_seed(seed)
		{}

		void play(std::istream& commands);
	};
}
