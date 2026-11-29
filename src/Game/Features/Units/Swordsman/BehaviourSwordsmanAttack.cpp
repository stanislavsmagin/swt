#include "BehaviourSwordsmanAttack.hpp"

#include "Game/Core/Combat/DamageOptions.hpp"
#include "Game/Core/Stats/StatName.hpp"
#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/Units/UnitQuery.hpp"
#include "Game/Core/World/IWorld.hpp"
#include "Game/Features/Effects/EffectStats.hpp"

#include <memory>
#include <stdexcept>

namespace sw::features
{
	namespace
	{
		constexpr auto AbilityName = "rending";
		constexpr std::uint32_t RaggedWoundEffectDuration = 1;
		constexpr auto PoisonDamageTaken = core::BasisPoint::fromPercent(100);

		constexpr core::DamageOptions Physical{.type = core::DamageType::Physical};
	}

	BehaviourSwordsmanAttack::BehaviourSwordsmanAttack(const Params& params) :
			_params(params)
	{
		if (_params.woundChance > core::BasisPoint::fromInt(1))
		{
			throw std::invalid_argument("Wound chance must not exceed 1");
		}
	}

	bool BehaviourSwordsmanAttack::tick(const core::Unit& self, core::IWorld& world)
	{
		const auto targets = core::UnitQuery::all(world).hittableBy(self, _params.reach);
		if (targets.empty())
		{
			return false;
		}
		const core::Unit* target = targets.random(world.random());

		if (world.random().roll(_params.woundChance))
		{
			world.notifyAbilityUsed(self.id(), AbilityName);
			world.damageUnit(self.id(), target->id(), _params.woundDamage, _params.reach, Physical);
			world.applyEffect(
					self.id(),
					target->id(),
					std::make_unique<EffectStats>(EffectStats::Params{
							.name = AbilityName,
							.unique = true,
							.stats = {{core::StatName::PoisonDamageTakenPercent, PoisonDamageTaken}},
					}),
					RaggedWoundEffectDuration);
		}
		else
		{
			world.damageUnit(self.id(), target->id(), _params.strength, _params.reach, Physical);
		}
		return true;
	}
}
