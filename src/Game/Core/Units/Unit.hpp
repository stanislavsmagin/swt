#pragma once

#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Effects/ActiveEffect.hpp"
#include "Game/Core/Stats/Stats.hpp"
#include "Game/Core/Units/IBehavior.hpp"
#include "IHitRule.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sw::core
{
	struct UnitSpec
	{
		std::string type;
		std::optional<std::uint32_t> hp;
		Size size;
		bool occupiesCell = true;
		std::unique_ptr<IBehavior> behavior;
		std::unique_ptr<IHitRule> hitRule;
		Stats stats;
	};

	class Unit final
	{
		friend class World;

	private:
		UnitId _id;
		std::string _type;
		Rect _area;
		std::optional<std::uint32_t> _hp;
		bool _occupiesCell;
		std::unique_ptr<IBehavior> _behavior;
		std::unique_ptr<IHitRule> _hitRule;
		std::optional<Position> _marchTarget;
		std::vector<std::unique_ptr<ActiveEffect>> _effects;
		Stats _stats;

	public:
		Unit(const UnitId id, const Position anchor, UnitSpec spec) :
				_id(id),
				_type(std::move(spec.type)),
				_area{.anchor = anchor, .size = spec.size},
				_hp(spec.hp),
				_occupiesCell(spec.occupiesCell),
				_behavior(std::move(spec.behavior)),
				_hitRule(std::move(spec.hitRule)),
				_stats(std::move(spec.stats))
		{
			if (!_behavior)
			{
				throw std::invalid_argument("Unit " + std::to_string(id) + " has no behavior");
			}
		}

		UnitId id() const
		{
			return _id;
		}

		const std::string& type() const
		{
			return _type;
		}

		const Rect& area() const
		{
			return _area;
		}

		std::optional<std::uint32_t> hp() const
		{
			return _hp;
		}

		bool isAlive() const
		{
			return !_hp || *_hp > 0;
		}

		bool occupiesCell() const
		{
			return _occupiesCell;
		}

		const std::optional<Position>& marchTarget() const
		{
			return _marchTarget;
		}

		Stats stats() const
		{
			Stats stats = _stats;
			for (const auto& active : _effects)
			{
				stats += active->effect().stats();
			}
			return stats;
		}

		bool canBeHitBy(const Rect& from, const ReachOptions& options) const
		{
			if (!_hp)
			{
				return false;
			}
			const auto dist = distance(from, _area);
			const auto realDistance = _hitRule ? _hitRule->realDistance(options.kind, dist) : std::optional{dist};
			return realDistance && options.range.contains(*realDistance);
		}
	};
}
