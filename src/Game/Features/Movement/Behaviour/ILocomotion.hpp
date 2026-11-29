#pragma once

#include "Game/Core/Common/Types.hpp"

namespace sw::core
{
	class Unit;
	class IWorld;
}

namespace sw::features
{
	class ILocomotion
	{
	public:
		virtual ~ILocomotion() = default;

		virtual bool moveTowards(const core::Unit& self, const core::Rect& target, core::IWorld& world) = 0;
	};
}
