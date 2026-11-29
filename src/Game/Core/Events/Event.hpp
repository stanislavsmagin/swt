#pragma once

#include "EventEffectApplied.hpp"
#include "EventEffectExpired.hpp"
#include "EventMapCreated.hpp"
#include "EventMarchEnded.hpp"
#include "EventMarchStarted.hpp"
#include "EventSimulationEnded.hpp"
#include "EventUnitAbilityUsed.hpp"
#include "EventUnitAttacked.hpp"
#include "EventUnitDied.hpp"
#include "EventUnitMoved.hpp"
#include "EventUnitSpawned.hpp"

#include <variant>

namespace sw::core
{
	using Event = std::variant<
			EventMapCreated,
			EventUnitSpawned,
			EventMarchStarted,
			EventMarchEnded,
			EventUnitMoved,
			EventUnitAbilityUsed,
			EventUnitAttacked,
			EventUnitDied,
			EventEffectApplied,
			EventEffectExpired,
			EventSimulationEnded>;
}
