#include "Game/Features/Movement/Behaviour/TargetPickerNearest.hpp"

#include "Game/Core/Units/Unit.hpp"
#include "Game/Core/Units/UnitQuery.hpp"
#include "Game/Core/World/IWorld.hpp"

namespace sw::features
{
	std::optional<core::Rect> TargetPickerNearest::pick(const core::Unit& self, core::IWorld& world)
	{
		const auto targets = core::UnitQuery::all(world).targetsFor(self);
		if (targets.empty())
		{
			return std::nullopt;
		}
		return targets.nearestTo(self.area())->area();
	}
}
