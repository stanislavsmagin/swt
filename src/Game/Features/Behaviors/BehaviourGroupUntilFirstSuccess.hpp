#pragma once

#include "Game/Core/Units/IBehavior.hpp"

#include <memory>
#include <utility>
#include <vector>

namespace sw::features
{
	class BehaviourGroupUntilFirstSuccess final : public core::IBehavior
	{
	private:
		std::vector<std::unique_ptr<core::IBehavior>> _children;

	public:
		template <class... TBehaviors>
		explicit BehaviourGroupUntilFirstSuccess(std::unique_ptr<TBehaviors>... children)
		{
			_children.reserve(sizeof...(children));
			(_children.push_back(std::move(children)), ...);
		}

		bool tick(const core::Unit& self, core::IWorld& world) override
		{
			for (const auto& child : _children)
			{
				if (child->tick(self, world))
				{
					return true;
				}
			}
			return false;
		}
	};
}
