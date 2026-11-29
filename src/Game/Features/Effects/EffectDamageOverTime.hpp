#pragma once

#include "Game/Core/Combat/DamageOptions.hpp"
#include "Game/Core/Effects/IEffect.hpp"
#include "Game/Core/Stats/Stats.hpp"

#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace sw::features
{
	class EffectDamageOverTime final : public core::IEffect
	{
	public:
		struct Params
		{
			std::string name;
			bool unique{};
			std::uint32_t totalDamage{};
			core::DamageOptions damageOptions{};
			core::Stats stats{};
		};

	private:
		Params _params;
		std::uint32_t _remainingDamage{};

	public:
		explicit EffectDamageOverTime(Params params);

		std::string_view name() const override
		{
			return _params.name;
		}

		bool unique() const override
		{
			return _params.unique;
		}

		const core::Stats& stats() const override
		{
			return _params.stats;
		}

		void tick(const core::ActiveEffect& self, const core::Unit& target, core::IWorld& world) override;
	};
}
