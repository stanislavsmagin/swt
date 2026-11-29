#include "World.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <string>
#include <utility>

namespace sw::core
{
	World::World(IEventHandler& events, const std::uint32_t seed) :
			_events(events),
			_random(seed)
	{}

	void World::createMap(const Size size)
	{
		if (_map)
		{
			throw std::runtime_error("Map is already created");
		}
		_map.emplace(size);
		emitEvent(EventMapCreated{size.width, size.height});
	}

	void World::march(const UnitId id, const Position target)
	{
		const Map& map = requireMap();
		Unit& unit = requireUnit(id);
		if (!map.contains(target))
		{
			throw std::runtime_error("March target is outside the map");
		}

		const auto [x, y] = unit.area().anchor;
		emitEvent(EventMarchStarted{unit.id(), x, y, target.x, target.y});

		if (unit.area().contains(target))
		{
			emitEvent(EventMarchEnded{unit.id(), x, y});
			unit._marchTarget.reset();
			return;
		}
		unit._marchTarget = target;
	}

	void World::tick()
	{
		if (_isFinished)
		{
			throw std::runtime_error("Simulation is finished");
		}

		++_tick;
		auto _anyUnitActed = false;

		_anyUnitActed |= processUnits();
		removeDeadUnits();

		_anyUnitActed |= processEffects();
		removeDeadUnits();

		if (!_anyUnitActed)
		{
			_isFinished = true;
			emitEvent(EventSimulationEnded{});
		}
	}

	// IUnitSpawner

	void World::spawnUnit(UnitId id, Position anchor, UnitSpec unitSpec)
	{
		Map& map = requireMap();
		if (_usedIds.contains(id))
		{
			throw std::runtime_error("Unit id is already used: " + std::to_string(id));
		}
		if (unitSpec.size.width == 0 || unitSpec.size.height == 0)
		{
			throw std::invalid_argument("Unit size must be positive");
		}
		const Rect area{.anchor = anchor, .size = unitSpec.size};
		if (!map.contains(area))
		{
			throw std::runtime_error("Spawn area is outside the map");
		}
		if (unitSpec.occupiesCell)
		{
			if (!map.isFree(area))
			{
				throw std::runtime_error("Spawn area is occupied");
			}
			map.occupy(area, id);
		}

		const auto& unit = _units.emplace_back(std::make_unique<Unit>(id, anchor, std::move(unitSpec)));
		_usedIds.insert(id);
		emitEvent(EventUnitSpawned{id, unit->type(), anchor.x, anchor.y});
	}

	// IWorld

	const Map& World::map() const
	{
		if (!_map)
		{
			throw std::runtime_error("Map is not created");
		}
		return *_map;
	}

	bool World::canPlace(const UnitId id, const Rect& area) const
	{
		const Map& map = this->map();
		const Unit& unit = requireUnit(id);
		return map.contains(area) && (!unit.occupiesCell() || map.isFree(area, id));
	}

	const Unit* World::getUnit(UnitId id) const
	{
		const auto it = std::find_if(
				_units.begin(), _units.end(), [id](const auto& unit) { return unit->id() == id && unit->isAlive(); });
		return it != _units.end() ? it->get() : nullptr;
	}

	std::vector<const Unit*> World::units() const
	{
		std::vector<const Unit*> result;
		result.reserve(_units.size());
		for (const auto& unit : _units)
		{
			if (unit->isAlive())
			{
				result.push_back(unit.get());
			}
		}
		return result;
	}

	bool World::moveUnit(const UnitId id, const Position destination)
	{
		Map& map = requireMap();
		Unit& unit = requireUnit(id);
		const Rect destinationRect{.anchor = destination, .size = unit.area().size};
		if (!canPlace(id, destinationRect))
		{
			return false;
		}

		if (unit.occupiesCell())
		{
			map.release(unit.area(), id);
			map.occupy(destinationRect, id);
		}

		unit._area = destinationRect;
		emitEvent(EventUnitMoved{unit.id(), destinationRect.anchor.x, destinationRect.anchor.y});

		return true;
	}

	void World::damageUnit(
			const UnitId sourceId,
			const UnitId targetId,
			const std::uint32_t damage,
			const ReachOptions& attackOptions,
			const DamageOptions& damageOptions)
	{
		const Unit& source = requireUnit(sourceId);
		const Unit* targetPtr = findUnit(targetId);
		if (!targetPtr)
		{
			return;
		}
		const Unit& target = *targetPtr;
		if (!target._hp)
		{
			throw std::logic_error("Unit " + std::to_string(targetId) + " has no HP and cannot be attacked");
		}
		if (!target.canBeHitBy(source.area(), attackOptions))
		{
			throw std::logic_error(
					"Unit " + std::to_string(targetId) + " cannot be hit by this attack of unit "
					+ std::to_string(sourceId));
		}

		applyDamage(ActionSource{.unitId = source.id(), .stats = source.stats()}, target.id(), damage, damageOptions);
	}

	void World::damageUnit(
			const ActiveEffect& source,
			const UnitId targetId,
			const std::uint32_t damage,
			const DamageOptions& damageOptions)
	{
		applyDamage(source.source(), targetId, damage, damageOptions);
	}

	void World::applyEffect(
			const UnitId sourceId, const UnitId targetId, std::unique_ptr<IEffect> effect, const std::uint32_t duration)
	{
		if (_phase != Phase::Units)
		{
			throw std::logic_error("Effects can only be applied by units during the units phase");
		}

		const Unit& sourceUnit = requireUnit(sourceId);
		Unit* targetPtr = findUnit(targetId);
		if (!targetPtr)
		{
			return;
		}

		if (!effect)
		{
			throw std::invalid_argument("Effect is null");
		}
		if (duration == 0)
		{
			throw std::invalid_argument("Effect duration must be positive");
		}

		Unit& target = *targetPtr;

		const auto replaced = std::find_if(
				target._effects.begin(),
				target._effects.end(),
				[&effect](const auto& active)
				{ return effect->unique() && active->effect().name() == effect->name(); });
		if (replaced != target._effects.end())
		{
			const auto oldEffect = std::move(*replaced);
			target._effects.erase(replaced);
			onEffectExpired(target, *oldEffect);
			if (!target.isAlive())
			{
				return;
			}
		}

		const auto effectId = effect->name();
		// в случае наложения эффекта на себя его статы тоже должны попасть в снимок
		ActiveEffect& newEffect = *target._effects.emplace_back(
				std::unique_ptr<ActiveEffect>(new ActiveEffect(ActionSource{}, duration, std::move(effect))));
		newEffect._source = ActionSource{.unitId = sourceId, .stats = sourceUnit.stats()};
		emitEvent(EventEffectApplied{targetId, sourceId, std::string(effectId), duration});

		PhaseScope scope(_phase, Phase::Effects);
		newEffect._effect->apply(newEffect, target, *this);
	}

	void World::notifyAbilityUsed(const UnitId unitId, const std::string_view abilityName)
	{
		requireUnit(unitId);
		emitEvent(EventUnitAbilityUsed{unitId, std::string(abilityName)});
	}

	Random& World::random()
	{
		return _random;
	}

	// private

	Map& World::requireMap()
	{
		return const_cast<Map&>(map());
	}

	const Unit& World::requireUnit(const UnitId id) const
	{
		const Unit* unit = getUnit(id);
		if (!unit)
		{
			throw std::runtime_error("Unknown unit: " + std::to_string(id));
		}
		return *unit;
	}

	Unit& World::requireUnit(const UnitId id)
	{
		return const_cast<Unit&>(std::as_const(*this).requireUnit(id));
	}

	Unit* World::findUnit(const UnitId id)
	{
		const auto unit = const_cast<Unit*>(std::as_const(*this).getUnit(id));
		if (!unit && !_usedIds.contains(id))
		{
			throw std::runtime_error("Unknown unit: " + std::to_string(id));
		}
		return unit;
	}

	void World::applyDamage(
			const ActionSource& source,
			const UnitId targetId,
			const std::uint32_t damage,
			const DamageOptions& damageOptions)
	{
		Unit* targetPtr = findUnit(targetId);
		if (!targetPtr)
		{
			return;
		}
		Unit& target = *targetPtr;
		if (!target._hp)
		{
			throw std::logic_error("Unit " + std::to_string(targetId) + " has no HP and cannot be damaged");
		}

		// (урон + прибавка) × (1 + процент), округление вниз; отрицательный итог не лечит, а даёт 0.
		// Прибавки и проценты источника (Dealt) и цели (Taken) складываются в одну корзину.
		const auto type = damageOptions.type;
		const auto additional = source.stats.get(damageDealtFlat(type)) + target.stats().get(damageTakenFlat(type));
		const auto percent = source.stats.get(damageDealtPercent(type)) + target.stats().get(damageTakenPercent(type));
		const auto modified = ((BasisPoint::fromInt(damage) + additional) * (BasisPoint::fromInt(1) + percent)).floor();

		auto& hp = *target._hp;
		if (hp > modified)
		{
			hp -= modified;
		}
		else
		{
			hp = 0;
		}
		emitEvent(EventUnitAttacked{source.unitId, targetId, static_cast<std::uint32_t>(modified), hp});

		if (!target.isAlive())
		{
			onUnitDied(target);
		}
	}

	void World::onUnitDied(Unit& unit)
	{
		if (unit.occupiesCell())
		{
			requireMap().release(unit.area(), unit.id());
		}

		const auto first = _dyingEffects.size();
		std::move(unit._effects.begin(), unit._effects.end(), std::back_inserter(_dyingEffects));
		unit._effects.clear();
		for (auto i = first; i < _dyingEffects.size(); ++i)
		{
			onEffectExpired(unit, *_dyingEffects[i]);
		}

		emitEvent(EventUnitDied{unit.id()});
	}

	bool World::processUnits()
	{
		PhaseScope scope(_phase, Phase::Units);
		bool anyActed = false;
		const auto count = _units.size();
		for (std::size_t i = 0; i < count; ++i)
		{
			Unit& unit = *_units[i];
			if (!unit.isAlive())
			{
				continue;
			}
			anyActed |= unit._behavior->tick(unit, *this);
			tryFinishMarch(unit);
		}
		return anyActed;
	}

	void World::tryFinishMarch(Unit& unit)
	{
		if (unit._marchTarget && unit.area().contains(*unit._marchTarget))
		{
			emitEvent(EventMarchEnded{unit.id(), unit.area().anchor.x, unit.area().anchor.y});
			unit._marchTarget.reset();
		}
	}

	bool World::processEffects()
	{
		PhaseScope scope(_phase, Phase::Effects);
		const auto anyTicked = std::any_of(
				_units.begin(),
				_units.end(),
				[](const auto& unit) { return unit->isAlive() && !unit->_effects.empty(); });

		for (const auto& unit : _units)
		{
			processUnitEffects(*unit);
		}
		for (const auto& unit : _units)
		{
			processExpiredUnitEffects(*unit);
		}
		return anyTicked;
	}

	void World::processUnitEffects(const Unit& unit)
	{
		for (std::size_t i = 0; i < unit._effects.size() && unit.isAlive(); ++i)
		{
			ActiveEffect& active = *unit._effects[i];
			active._effect->tick(active, unit, *this);
		}
	}

	void World::processExpiredUnitEffects(Unit& unit)
	{
		std::size_t i = 0;
		while (i < unit._effects.size() && unit.isAlive())
		{
			if (--unit._effects[i]->_remainingTicks > 0)
			{
				++i;
				continue;
			}

			const auto expired = std::move(unit._effects[i]);
			unit._effects.erase(unit._effects.begin() + static_cast<std::ptrdiff_t>(i));
			onEffectExpired(unit, *expired);
		}
	}

	void World::onEffectExpired(const Unit& unit, ActiveEffect& active)
	{
		PhaseScope scope(_phase, Phase::Effects);
		active._effect->expire(active, unit, *this);
		emitEvent(EventEffectExpired{unit.id(), std::string(active._effect->name())});
	}

	void World::removeDeadUnits()
	{
		std::erase_if(_units, [](const auto& unit) { return !unit->isAlive(); });
		_dyingEffects.clear();
	}
}
