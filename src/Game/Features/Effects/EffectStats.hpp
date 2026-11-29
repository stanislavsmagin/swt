#pragma once

#include "Game/Core/Effects/IEffect.hpp"
#include "Game/Core/Stats/Stats.hpp"

#include <string>
#include <string_view>
#include <utility>

namespace sw::features
{
	class EffectStats final : public core::IEffect
	{
	public:
		struct Params
		{
			std::string name;
			bool unique{};
			core::Stats stats{};
		};

	private:
		Params _params;

	public:
		explicit EffectStats(Params params) :
				_params(std::move(params))
		{}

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
	};
}
