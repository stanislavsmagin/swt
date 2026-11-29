#pragma once

#include "ITargetPicker.hpp"

namespace sw::features
{
	class TargetPickerNearest final : public ITargetPicker
	{
	public:
		std::optional<core::Rect> pick(const core::Unit& self, core::IWorld& world) override;
	};
}
