#pragma once

#include "Game/Core/Combat/ActionSource.hpp"
#include "Game/Core/Effects/IEffect.hpp"

#include <cstdint>
#include <memory>
#include <utility>

namespace sw::core
{
	class ActiveEffect final
	{
		friend class World;

	private:
		ActionSource _source;
		std::uint32_t _remainingTicks{};
		std::unique_ptr<IEffect> _effect;

		ActiveEffect(ActionSource source, const std::uint32_t remainingTicks, std::unique_ptr<IEffect> effect) :
				_source(std::move(source)),
				_remainingTicks(remainingTicks),
				_effect(std::move(effect))
		{}

	public:
		ActiveEffect(const ActiveEffect&) = delete;

		ActiveEffect& operator=(const ActiveEffect&) = delete;

		ActiveEffect(ActiveEffect&&) = delete;

		ActiveEffect& operator=(ActiveEffect&&) = delete;

		const ActionSource& source() const
		{
			return _source;
		}

		std::uint32_t remainingTicks() const
		{
			return _remainingTicks;
		}

		const IEffect& effect() const
		{
			return *_effect;
		}
	};
}
