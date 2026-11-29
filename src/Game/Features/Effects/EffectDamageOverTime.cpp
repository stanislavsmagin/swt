#include "EffectDamageOverTime.hpp"

#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/World/IWorld.hpp"

#include <utility>

namespace sw::features
{
	EffectDamageOverTime::EffectDamageOverTime(Params params) :
			_params(std::move(params)),
			_remainingDamage(_params.totalDamage)
	{}

	void EffectDamageOverTime::tick(const core::ActiveEffect& self, const core::Unit& target, core::IWorld& world)
	{
		const auto damage = _remainingDamage / self.remainingTicks();
		_remainingDamage -= damage;
		if (damage > 0)
		{
			world.damageUnit(self, target.id(), damage, _params.damageOptions);
		}
	}
}
