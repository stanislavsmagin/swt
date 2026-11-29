#pragma once

#include "Game/Core/Common/Types.hpp"
#include "Game/Core/World/IWorld.hpp"

#include <cstdint>
#include <optional>
#include <utility>

namespace sw::features
{
	namespace details
	{
		constexpr std::pair<std::int32_t, std::int32_t> Neighbours[] = {
				{-1, -1},
				{0, -1},
				{1, -1},
				{-1, 0},
				{1, 0},
				{-1, 1},
				{0, 1},
				{1, 1},
		};
	}

	inline std::optional<core::Rect> nextStep(
			const core::IWorld& world, const core::UnitId self, const core::Rect& from, const core::Rect& to)
	{
		std::optional<core::Rect> bestNextStep;
		auto bestPathPrice = getStepScore(from, to);

		for (const auto [dx, dy] : details::Neighbours)
		{
			const auto nextStep = from.shifted(dx, dy);
			if (!nextStep || !world.canPlace(self, *nextStep))
			{
				continue;
			}
			if (const auto pathPrice = getStepScore(*nextStep, to); pathPrice < bestPathPrice)
			{
				bestNextStep = nextStep;
				bestPathPrice = pathPrice;
			}
		}
		return bestNextStep;
	}
}
