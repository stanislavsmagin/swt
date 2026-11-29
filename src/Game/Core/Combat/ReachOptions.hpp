#pragma once

#include "Game/Core/Common/Types.hpp"

namespace sw::core
{
	enum class ReachKind
	{
		Melee,
		Ranged,
	};

	struct ReachOptions
	{
		ReachKind kind{};
		Range range{};
	};
}
