#include "BehaviourHunterRangedAttack.hpp"

#include "Game/Core/Combat/DamageOptions.hpp"
#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/Units/UnitQuery.hpp"
#include "Game/Core/World/IWorld.hpp"
#include "Game/Features/Effects/EffectDamageOverTime.hpp"

#include <memory>
#include <stdexcept>

namespace sw::features
{
	namespace
	{
		constexpr auto AbilityName = "poison_arrows";
		constexpr std::uint32_t PoisonDuration = 5;

		constexpr core::Range MeleeRange{.min = 1, .max = 1};
		constexpr core::DamageOptions Physical{.type = core::DamageType::Physical};
		constexpr core::DamageOptions Poison{.type = core::DamageType::Poison};
	}

	BehaviourHunterRangedAttack::BehaviourHunterRangedAttack(const Params& params) :
			_params(params)
	{
		if (_params.poisonChance > core::BasisPoint::fromInt(1))
		{
			throw std::invalid_argument("Poison chance must not exceed 1");
		}
	}

	bool BehaviourHunterRangedAttack::tick(const core::Unit& self, core::IWorld& world)
	{
		const auto hasNeighbours = !core::UnitQuery::all(world).except(self).inRange(self.area(), MeleeRange).empty();
		if (hasNeighbours)
		{
			return false;
		}

		const auto targets = core::UnitQuery::all(world).hittableBy(self, _params.reach);
		if (targets.empty())
		{
			return false;
		}
		const core::Unit* target = targets.random(world.random());

		if (world.random().roll(_params.poisonChance))
		{
			world.notifyAbilityUsed(self.id(), AbilityName);
			world.applyEffect(
					self.id(),
					target->id(),
					std::make_unique<EffectDamageOverTime>(EffectDamageOverTime::Params{
							.name = AbilityName,
							.totalDamage = _params.poison,
							.damageOptions = Poison,
					}),
					PoisonDuration);
		}
		else
		{
			world.damageUnit(self.id(), target->id(), _params.agility, _params.reach, Physical);
		}
		return true;
	}
}
