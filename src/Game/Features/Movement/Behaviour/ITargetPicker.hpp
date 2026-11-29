#pragma once

#include "Game/Core/Common/Types.hpp"

#include <optional>

namespace sw::core
{
	class Unit;
	class IWorld;
}

namespace sw::features
{
	class ITargetPicker
	{
	public:
		virtual ~ITargetPicker() = default;

		virtual std::optional<core::Rect> pick(const core::Unit& self, core::IWorld& world) = 0;
	};
}
