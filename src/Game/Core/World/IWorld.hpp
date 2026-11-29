#pragma once

#include "Game/Core/Combat/DamageOptions.hpp"
#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/Random.hpp"
#include "Game/Core/Common/Types.hpp"
#include "IUnitSpawner.hpp"
#include "Map.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

namespace sw::core
{
	class ActiveEffect;
	class IEffect;
	class Unit;

	class IWorld : public IUnitSpawner
	{
		friend class UnitQuery;

	public:
		~IWorld() override = default;

		virtual const Map& map() const = 0;

		virtual bool canPlace(UnitId id, const Rect& area) const = 0;

		virtual const Unit* getUnit(UnitId id) const = 0;

		virtual bool moveUnit(UnitId id, Position anchor) = 0;

		virtual void damageUnit(
				UnitId sourceId,
				UnitId targetId,
				std::uint32_t damage,
				const ReachOptions& attackOptions,
				const DamageOptions& damageOptions) = 0;

		virtual void damageUnit(
				const ActiveEffect& source, UnitId targetId, std::uint32_t damage, const DamageOptions& damageOptions)
				= 0;

		virtual void applyEffect(
				UnitId sourceId, UnitId targetId, std::unique_ptr<IEffect> effect, std::uint32_t duration) = 0;

		virtual void notifyAbilityUsed(UnitId unitId, std::string_view abilityName) = 0;

		virtual Random& random() = 0;

	private:
		virtual std::vector<const Unit*> units() const = 0;
	};
}
