#pragma once

#include "Game/Core/Stats/Stats.hpp"

#include <string_view>

namespace sw::core
{
	class ActiveEffect;
	class IWorld;
	class Unit;

	class IEffect
	{
	public:
		virtual ~IEffect() = default;

		virtual std::string_view name() const = 0;

		virtual bool unique() const
		{
			return false;
		}

		virtual const Stats& stats() const
		{
			static const Stats empty;
			return empty;
		}

		virtual void apply(const ActiveEffect& self, const Unit& target, IWorld&) {}

		virtual void tick(const ActiveEffect& self, const Unit& target, IWorld&) {}

		virtual void expire(const ActiveEffect& self, const Unit& target, IWorld&) {}
	};
}
