#pragma once

#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Events/Event.hpp"

namespace sw::core
{
	class IEventHandler
	{
	public:
		virtual ~IEventHandler() = default;

		virtual void onEvent(Tick tick, const Event& event) = 0;
	};
}
