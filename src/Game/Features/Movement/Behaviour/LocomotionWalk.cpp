#include "LocomotionWalk.hpp"

#include "Game/Features/Movement/PathFinder.hpp"
#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/World/IWorld.hpp"

#include <stdexcept>

namespace sw::features
{
    LocomotionWalk::LocomotionWalk(const std::uint32_t speed) : _speed(speed)
    {
        if (_speed == 0)
        {
            throw std::invalid_argument("Movement speed must be positive");
        }
    }

    bool LocomotionWalk::moveTowards(const core::Unit& self, const core::Rect& target, core::IWorld& world)
    {
        bool moved = false;
        for (std::uint32_t i = 0; i < _speed && core::distance(self.area(), target) > 0; ++i)
        {
            const auto nextStep = features::nextStep(world, self.id(), self.area(), target);
            if (!nextStep || !world.moveUnit(self.id(), nextStep->anchor))
            {
                break;
            }
            moved = true;
        }
        return moved;
    }
}
