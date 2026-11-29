#pragma once

#include "Game/Core/Combat/ReachOptions.hpp"
#include "Game/Core/Common/BasisPoint.hpp"
#include "Game/Core/Units/IBehavior.hpp"

#include <cstdint>

namespace sw::features
{
	class BehaviourSwordsmanAttack final : public core::IBehavior
	{
	public:
		struct Params
		{
			std::uint32_t strength{};
			core::ReachOptions reach{};
			core::BasisPoint woundChance{};
			std::uint32_t woundDamage{};
		};

	private:
		Params _params;

	public:
		explicit BehaviourSwordsmanAttack(const Params& params);

		bool tick(const core::Unit& self, core::IWorld& world) override;
	};
}
