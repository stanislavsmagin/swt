#include "App/LogEventHandler.hpp"
#include "App/ScenarioSimulation.hpp"
#include "App/Visualization/Visualizer.hpp"
#include "Game/Core/Events/IEventHandler.hpp"
#include "IO/System/EventSystem.hpp"

#include <fstream>
#include <iostream>
#include <memory>
#include <random>

namespace
{
	std::unique_ptr<sw::core::IEventHandler> makeEventHandler(const bool visualize, sw::EventSystem& eventSystem)
	{
		if (visualize)
		{
			return std::make_unique<sw::app::Visualizer>(std::cout);
		}
		return std::make_unique<sw::app::LogEventHandler>(eventSystem);
	}
}

int main(int argc, char** argv)
{
	using namespace sw;

	const bool visualize = argc == 3 && std::string(argv[2]) == "--visualize";
	if (argc != 2 && !visualize)
	{
		std::cerr << "Usage: swt <commands-file> [--visualize]\n";
		return 1;
	}

	try
	{
		const std::string commandsFile = argv[1];
		std::ifstream input(commandsFile);
		if (!input)
		{
			throw std::runtime_error("Error: Commands file not found: " + commandsFile);
		}

		EventSystem eventSystem;
		const auto eventHandler = makeEventHandler(visualize, eventSystem);
		app::ScenarioSimulation simulation(*eventHandler, std::random_device{}());
		simulation.play(input);
	}
	catch (const std::exception& error)
	{
		std::cerr << "Error: " << error.what() << '\n';
		return 1;
	}

	return 0;
}
