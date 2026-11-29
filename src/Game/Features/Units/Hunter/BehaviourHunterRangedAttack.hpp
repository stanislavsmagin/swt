#pragma once

#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/BasisPoint.hpp"
#include "Game/Core/Units/IBehavior.hpp"

#include <cstdint>

namespace sw::features
{
	class BehaviourHunterRangedAttack final : public core::IBehavior
	{
	public:
		struct Params
		{
			std::uint32_t agility{};
			core::ReachOptions reach{};
			core::BasisPoint poisonChance{};
			std::uint32_t poison{};
		};

	private:
		Params _params;

	public:
		explicit BehaviourHunterRangedAttack(const Params& params);

		bool tick(const core::Unit& self, core::IWorld& world) override;
	};
}
