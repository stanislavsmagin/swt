#include "UnitSwordsman.hpp"

#include "BehaviourSwordsmanAttack.hpp"
#include "Game/Features/Behaviors/BehaviourGroupUntilFirstSuccess.hpp"
#include "Game/Features/Movement/Behaviour/BehaviourMove.hpp"
#include "Game/Features/Movement/Behaviour/LocomotionWalk.hpp"
#include "Game/Features//Movement/Behaviour/TargetPickerNearest.hpp"

#include <memory>

namespace sw::features
{
    namespace
    {
        constexpr std::uint32_t MeleeDistance = 1;
        constexpr std::uint32_t Speed = 1;
    }

    core::UnitSpec makeSwordsman(const SwordsmanParams& params)
    {
        const core::ReachOptions melee{
            .kind = core::ReachKind::Melee,
            .range = core::Range{.min = MeleeDistance, .max = MeleeDistance},
        };

        return core::UnitSpec{
            .type = "swordsman",
            .hp = params.hp,
            .size = {.width = 1, .height = 1},
            .occupiesCell = true,
            .behavior = std::make_unique<BehaviourGroupUntilFirstSuccess>(
                // «Рваные раны» с шансом или обычная атака
                std::make_unique<BehaviourSwordsmanAttack>(BehaviourSwordsmanAttack::Params{
                    .strength = params.strength,
                    .reach = melee,
                    .woundChance = core::BasisPoint::fromPermille(params.chance),
                    .woundDamage = params.rending,
                }),
                // атаковать некого — идём
                std::make_unique<BehaviourMove>(
                    std::make_unique<LocomotionWalk>(Speed),
                    std::make_unique<TargetPickerNearest>()
                )
            ),
        };
    }
}
