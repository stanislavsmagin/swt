#include "BehaviourMove.hpp"

#include "Game/Core/Units/Unit.hpp"

#include <stdexcept>
#include <utility>

namespace sw::features
{
	BehaviourMove::BehaviourMove(std::unique_ptr<ILocomotion> locomotion, std::unique_ptr<ITargetPicker> picker) :
			_locomotion(std::move(locomotion)),
			_picker(std::move(picker))
	{
		if (!_locomotion)
		{
			throw std::invalid_argument("Locomotion is null");
		}
	}

	bool BehaviourMove::tick(const core::Unit& self, core::IWorld& world)
	{
		std::optional<core::Rect> target;
		if (const auto& marchTarget = self.marchTarget())
		{
			target = core::Rect::cell(*marchTarget);
		}
		else if (_picker)
		{
			target = _picker->pick(self, world);
		}
		if (!target)
		{
			return false;
		}
		return _locomotion->moveTowards(self, *target, world);
	}
}
