#pragma once

#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/Random.hpp"
#include "Game/Core/Common/Types.hpp"

#include <algorithm>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace sw::core
{
	class IWorld;
	class Unit;

	class UnitQuery
	{
	private:
		std::vector<const Unit*> _units;

		explicit UnitQuery(std::vector<const Unit*> units) :
				_units(std::move(units))
		{}

	public:
		static UnitQuery all(const IWorld& world);

		UnitQuery& targetsFor(const Unit& source) &;

		UnitQuery targetsFor(const Unit& source) &&;

		UnitQuery& hittableBy(const Unit& source, const ReachOptions& options) &;

		UnitQuery hittableBy(const Unit& source, const ReachOptions& options) &&;

		UnitQuery& except(const Unit& unit) &;

		UnitQuery except(const Unit& unit) &&;

		UnitQuery& inRange(const Rect& from, Range range) &;

		UnitQuery inRange(const Rect& from, Range range) &&;

		template <class TPredicate>
		UnitQuery& where(TPredicate predicate) &
		{
			std::erase_if(_units, [&predicate](const Unit* unit) { return !predicate(*unit); });
			return *this;
		}

		template <class TPredicate>
		UnitQuery where(TPredicate predicate) &&
		{
			where(std::move(predicate));
			return std::move(*this);
		}

		const Unit* nearestTo(const Rect& area) const;

		const Unit* random(Random& random) const;

		const Unit* first() const;

		bool empty() const
		{
			return _units.empty();
		}

		std::size_t size() const
		{
			return _units.size();
		}

		auto begin() const
		{
			return _units.cbegin();
		}

		auto end() const
		{
			return _units.cend();
		}
	};
}
