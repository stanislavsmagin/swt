#pragma once

#include "ViewState.hpp"

#include <cstdint>
#include <string>

namespace sw::app
{
	struct FrameLimits
	{
		std::uint32_t maxColumns = 40;
		std::uint32_t maxRows = 30;
	};

	std::string renderFrame(const ViewState& state, FrameLimits limits = {});
}
