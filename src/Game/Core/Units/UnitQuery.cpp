#include "UnitQuery.hpp"

#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/World/IWorld.hpp"

namespace sw::core
{
	UnitQuery UnitQuery::all(const IWorld& world)
	{
		return UnitQuery(world.units());
	}

	UnitQuery& UnitQuery::targetsFor(const Unit& source) &
	{
		std::erase_if(
				_units, [&source](const Unit* unit) { return unit->id() == source.id() || !unit->hp().has_value(); });
		return *this;
	}

	UnitQuery UnitQuery::targetsFor(const Unit& source) &&
	{
		targetsFor(source);
		return std::move(*this);
	}

	UnitQuery& UnitQuery::hittableBy(const Unit& source, const ReachOptions& options) &
	{
		targetsFor(source);
		std::erase_if(
				_units, [&source, &options](const Unit* unit) { return !unit->canBeHitBy(source.area(), options); });
		return *this;
	}

	UnitQuery UnitQuery::hittableBy(const Unit& source, const ReachOptions& options) &&
	{
		hittableBy(source, options);
		return std::move(*this);
	}

	UnitQuery& UnitQuery::except(const Unit& unit) &
	{
		std::erase_if(_units, [&unit](const Unit* candidate) { return candidate->id() == unit.id(); });
		return *this;
	}

	UnitQuery UnitQuery::except(const Unit& unit) &&
	{
		except(unit);
		return std::move(*this);
	}

	UnitQuery& UnitQuery::inRange(const Rect& from, const Range range) &
	{
		std::erase_if(
				_units, [&from, range](const Unit* unit) { return !range.contains(distance(from, unit->area())); });
		return *this;
	}

	UnitQuery UnitQuery::inRange(const Rect& from, const Range range) &&
	{
		inRange(from, range);
		return std::move(*this);
	}

	const Unit* UnitQuery::nearestTo(const Rect& area) const
	{
		const auto nearest = std::min_element(
				_units.begin(),
				_units.end(),
				[&area](const Unit* a, const Unit* b)
				{ return distance(area, a->area()) < distance(area, b->area()); });
		return nearest != _units.end() ? *nearest : nullptr;
	}

	const Unit* UnitQuery::random(Random& random) const
	{
		return _units.empty() ? nullptr : _units[random.range(0, _units.size() - 1)];
	}

	const Unit* UnitQuery::first() const
	{
		return _units.empty() ? nullptr : _units.front();
	}
}
