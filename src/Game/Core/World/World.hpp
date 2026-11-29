#pragma once

#include "Game/Core/Common/Random.hpp"
#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Events/IEventHandler.hpp"
#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/World/IWorld.hpp"
#include "Game/Core/World/Map.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace sw::core
{
	class World final : public IWorld
	{
	private:
		enum class Phase
		{
			Idle,
			Units,
			Effects,
		};

		class PhaseScope final
		{
		private:
			Phase& _phase;
			Phase _previous;

		public:
			PhaseScope(Phase& phase, const Phase next) :
					_phase(phase),
					_previous(std::exchange(phase, next))
			{}

			~PhaseScope()
			{
				_phase = _previous;
			}

			PhaseScope(const PhaseScope&) = delete;

			PhaseScope& operator=(const PhaseScope&) = delete;
		};

		IEventHandler& _events;
		Random _random;
		Tick _tick = 0;
		bool _isFinished = false;
		Phase _phase = Phase::Idle;
		std::optional<Map> _map;
		std::vector<std::unique_ptr<Unit>> _units;
		std::unordered_set<UnitId> _usedIds;
		std::vector<std::unique_ptr<ActiveEffect>> _dyingEffects;

	public:
		World(IEventHandler& events, std::uint32_t seed);

		void createMap(Size size);

		void march(UnitId id, Position target);

		void tick();

		bool isFinished() const
		{
			return _isFinished;
		}

		// IUnitSpawner

		void spawnUnit(UnitId id, Position anchor, UnitSpec unitSpec) override;

		// IWorld

		const Map& map() const override;

		bool canPlace(UnitId id, const Rect& area) const override;

		const Unit* getUnit(UnitId id) const override;

		bool moveUnit(UnitId id, Position destination) override;

		void damageUnit(
				UnitId sourceId,
				UnitId targetId,
				std::uint32_t damage,
				const ReachOptions& attackOptions,
				const DamageOptions& damageOptions) override;

		void damageUnit(
				const ActiveEffect& source,
				UnitId targetId,
				std::uint32_t damage,
				const DamageOptions& damageOptions) override;

		void applyEffect(
				UnitId sourceId, UnitId targetId, std::unique_ptr<IEffect> effect, std::uint32_t duration) override;

		void notifyAbilityUsed(UnitId unitId, std::string_view abilityName) override;

		Random& random() override;

	private:
		Map& requireMap();

		const Unit& requireUnit(UnitId id) const;

		Unit& requireUnit(UnitId id);

		Unit* findUnit(UnitId id);

		void applyDamage(
				const ActionSource& source, UnitId targetId, std::uint32_t damage, const DamageOptions& damageOptions);

		void onUnitDied(Unit& unit);

		void onEffectExpired(const Unit& unit, ActiveEffect& active);

		void removeDeadUnits();

		void tryFinishMarch(Unit& unit);

		bool processUnits();

		bool processEffects();

		void processUnitEffects(const Unit& unit);

		void processExpiredUnitEffects(Unit& unit);

		template <class TEvent>
		void emitEvent(TEvent event)
		{
			_events.onEvent(_tick, Event{std::move(event)});
		}

		std::vector<const Unit*> units() const override;
	};
}
