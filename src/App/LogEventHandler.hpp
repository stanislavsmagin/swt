#pragma once

#include "Game/Core/Events/IEventHandler.hpp"
#include "IO/Events/MapCreated.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/UnitAbilityUsed.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "IO/Events/UnitDied.hpp"
#include "IO/Events/UnitMoved.hpp"
#include "IO/Events/UnitSpawned.hpp"
#include "IO/System/EventSystem.hpp"

#include <variant>

namespace sw::app
{
	class LogEventHandler final : public core::IEventHandler
	{
	private:
		EventSystem& _events;

	public:
		explicit LogEventHandler(EventSystem& events) :
				_events(events)
		{}

		void onEvent(const core::Tick tick, const core::Event& event) override
		{
			std::visit([&](const auto& e) { handle(tick, e); }, event);
		}

	private:
		void handle(const core::Tick tick, const core::EventMapCreated& e)
		{
			_events.event(tick, io::MapCreated{e.width, e.height});
		}

		void handle(const core::Tick tick, const core::EventUnitSpawned& e)
		{
			_events.event(tick, io::UnitSpawned{e.unitId, e.unitType, e.x, e.y});
		}

		void handle(const core::Tick tick, const core::EventMarchStarted& e)
		{
			_events.event(tick, io::MarchStarted{e.unitId, e.x, e.y, e.targetX, e.targetY});
		}

		void handle(const core::Tick tick, const core::EventMarchEnded& e)
		{
			_events.event(tick, io::MarchEnded{e.unitId, e.x, e.y});
		}

		void handle(const core::Tick tick, const core::EventUnitMoved& e)
		{
			_events.event(tick, io::UnitMoved{e.unitId, e.x, e.y});
		}

		void handle(const core::Tick tick, const core::EventUnitAbilityUsed& e)
		{
			_events.event(tick, io::UnitAbilityUsed{e.abilityUnitId, e.abilityName});
		}

		void handle(const core::Tick tick, const core::EventUnitAttacked& e)
		{
			_events.event(tick, io::UnitAttacked{e.attackerUnitId, e.targetUnitId, e.damage, e.targetHp});
		}

		void handle(const core::Tick tick, const core::EventUnitDied& e)
		{
			_events.event(tick, io::UnitDied{e.unitId});
		}

		void handle(core::Tick, const core::EventEffectApplied&) {}

		void handle(core::Tick, const core::EventEffectExpired&) {}

		void handle(core::Tick, const core::EventSimulationEnded&) {}
	};
}
