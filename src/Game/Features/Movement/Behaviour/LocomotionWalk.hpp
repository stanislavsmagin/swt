#pragma once

#include "ILocomotion.hpp"

#include <cstdint>

namespace sw::features
{
	class LocomotionWalk final : public ILocomotion
	{
	private:
		std::uint32_t _speed;

	public:
		explicit LocomotionWalk(std::uint32_t speed);

		bool moveTowards(const core::Unit& self, const core::Rect& target, core::IWorld& world) override;
	};
}
