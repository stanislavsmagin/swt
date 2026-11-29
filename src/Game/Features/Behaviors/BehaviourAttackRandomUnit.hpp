#pragma once

#include "Game/Core/Combat/DamageOptions.hpp"
#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/Types.hpp"
#include "Game/Core/Units/IBehavior.hpp"

#include <cstdint>

namespace sw::features
{
	class BehaviourAttackRandomUnit final : public core::IBehavior
	{
	private:
		std::uint32_t _damage;
		core::ReachOptions _attackOptions;
		core::DamageOptions _damageOptions;

	public:
		BehaviourAttackRandomUnit(
				const std::uint32_t damage,
				const core::ReachOptions& attackOptions,
				const core::DamageOptions& damageOptions) :
				_damage(damage),
				_attackOptions(attackOptions),
				_damageOptions(damageOptions)
		{}

		bool tick(const core::Unit& self, core::IWorld& world) override;
	};
}
