#include "BehaviourAttackRandomUnit.hpp"

#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/Units/UnitQuery.hpp"
#include "Game/Core/World/IWorld.hpp"

namespace sw::features
{
	bool BehaviourAttackRandomUnit::tick(const core::Unit& self, core::IWorld& world)
	{
		const auto targets = core::UnitQuery::all(world).hittableBy(self, _attackOptions);
		if (targets.empty())
		{
			return false;
		}

		const core::Unit* target = targets.random(world.random());
		world.damageUnit(self.id(), target->id(), _damage, _attackOptions, _damageOptions);
		return true;
	}
}
