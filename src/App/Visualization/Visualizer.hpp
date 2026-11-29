#pragma once

#include "Game/Core/Events/IEventHandler.hpp"
#include "ViewState.hpp"

#include <cstdint>
#include <optional>
#include <ostream>

namespace sw::app
{
	class Visualizer final : public core::IEventHandler
	{
	private:
		std::ostream& _out;
		ViewState _state;
		std::optional<std::uint64_t> _tick;

	public:
		explicit Visualizer(std::ostream& out);

		void onEvent(core::Tick tick, const core::Event& event) override;

	private:
		void render(bool withDelay) const;
	};
}
