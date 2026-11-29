#pragma once

#include "Game/Core/Units/IBehavior.hpp"
#include "Game/Features/Movement/Behaviour/ILocomotion.hpp"
#include "Game/Features/Movement/Behaviour/ITargetPicker.hpp"

#include <memory>

namespace sw::features
{
	class BehaviourMove final : public core::IBehavior
	{
	private:
		std::unique_ptr<ILocomotion> _locomotion;
		std::unique_ptr<ITargetPicker> _picker;

	public:
		BehaviourMove(std::unique_ptr<ILocomotion> locomotion, std::unique_ptr<ITargetPicker> picker);

		bool tick(const core::Unit& self, core::IWorld& world) override;
	};
}
