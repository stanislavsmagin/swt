#pragma once

#include "Game/Core/Combat/ReachOptions.hpp"

#include <cstdint>
#include <optional>

namespace sw::core
{
	class IHitRule
	{
	public:
		virtual ~IHitRule() = default;

		virtual std::optional<std::uint32_t> realDistance(ReachKind kind, std::uint32_t distance) const = 0;
	};
}
