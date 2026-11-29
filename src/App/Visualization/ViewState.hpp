#pragma once

#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Events/EventEffectApplied.hpp"
#include "Game/Core/Events/EventEffectExpired.hpp"
#include "Game/Core/Events/EventMapCreated.hpp"
#include "Game/Core/Events/EventMarchEnded.hpp"
#include "Game/Core/Events/EventMarchStarted.hpp"
#include "Game/Core/Events/EventSimulationEnded.hpp"
#include "Game/Core/Events/EventUnitAbilityUsed.hpp"
#include "Game/Core/Events/EventUnitAttacked.hpp"
#include "Game/Core/Events/EventUnitDied.hpp"
#include "Game/Core/Events/EventUnitMoved.hpp"
#include "Game/Core/Events/EventUnitSpawned.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace sw::app
{
	struct MapView
	{
		std::uint32_t width{};
		std::uint32_t height{};
	};

	struct UnitView
	{
		core::UnitId id{};
		std::string type;
		std::uint32_t x{};
		std::uint32_t y{};
		std::optional<std::uint32_t> hp;
		bool attackedThisTick = false;
		bool onMarch = false;
	};

	class ViewState
	{
	private:
		std::uint64_t _tick = 0;
		std::optional<MapView> _map;
		std::vector<UnitView> _units;
		std::vector<std::string> _tickEvents;
		bool _isFinished = false;

	public:
		void beginTick(std::uint64_t tick);

		void update(const core::EventMapCreated& event);

		void update(const core::EventUnitSpawned& event);

		void update(const core::EventUnitMoved& event);

		void update(const core::EventUnitAttacked& event);

		void update(const core::EventUnitDied& event);

		void update(const core::EventMarchStarted& event);

		void update(const core::EventMarchEnded& event);

		void update(const core::EventUnitAbilityUsed& event);

		void update(const core::EventEffectApplied& event);

		void update(const core::EventEffectExpired& event);

		void update(const core::EventSimulationEnded& event);

		std::uint64_t tick() const
		{
			return _tick;
		}

		const std::optional<MapView>& map() const
		{
			return _map;
		}

		const std::vector<UnitView>& units() const
		{
			return _units;
		}

		const std::vector<std::string>& tickEvents() const
		{
			return _tickEvents;
		}

		bool isFinished() const
		{
			return _isFinished;
		}

	private:
		void record(std::string line);

		UnitView* findUnitView(std::uint32_t id);
	};
}
