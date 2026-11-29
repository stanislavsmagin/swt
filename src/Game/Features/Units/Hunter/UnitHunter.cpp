#include "UnitHunter.hpp"

#include "BehaviourHunterRangedAttack.hpp"
#include "Game/Features/Behaviors/BehaviourAttackRandomUnit.hpp"
#include "Game/Features/Behaviors/BehaviourGroupUntilFirstSuccess.hpp"
#include "Game/Features/Movement/Behaviour/BehaviourMove.hpp"
#include "Game/Features/Movement/Behaviour/LocomotionWalk.hpp"
#include "Game/Features/Movement/Behaviour/TargetPickerNearest.hpp"

#include <memory>

namespace sw::features
{
	namespace
	{
		constexpr std::uint32_t MinRangedDistance = 2;
		constexpr std::uint32_t MeleeDistance = 1;
		constexpr std::uint32_t Speed = 1;
	}

	core::UnitSpec makeHunter(const HunterParams& params)
	{
		const core::ReachOptions melee{
				.kind = core::ReachKind::Melee,
				.range = core::Range{.min = MeleeDistance, .max = MeleeDistance},
		};
		const core::ReachOptions ranged{
				.kind = core::ReachKind::Ranged,
				.range = core::Range{.min = MinRangedDistance, .max = params.range},
		};
		const core::DamageOptions physical{.type = core::DamageType::Physical};

		return core::UnitSpec{
				.type = "hunter",
				.hp = params.hp,
				.size = {.width = 1, .height = 1},
				.occupiesCell = true,
				.behavior = std::make_unique<BehaviourGroupUntilFirstSuccess>(
						// «Отравленные стрелы» с шансом или дальняя атака
						std::make_unique<BehaviourHunterRangedAttack>(BehaviourHunterRangedAttack::Params{
								.agility = params.agility,
								.reach = ranged,
								.poisonChance = core::BasisPoint::fromPermille(params.chance),
								.poison = params.poison,
						}),
						// ближняя атака
						std::make_unique<BehaviourAttackRandomUnit>(params.strength, melee, physical),
						// атаковать некого — идём
						std::make_unique<BehaviourMove>(
								std::make_unique<LocomotionWalk>(Speed), std::make_unique<TargetPickerNearest>())),
		};
	}
}
