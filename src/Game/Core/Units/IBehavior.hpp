#pragma once

namespace sw::core
{
	class Unit;
	class IWorld;

	class IBehavior
	{
	public:
		virtual ~IBehavior() = default;

		virtual bool tick(const Unit& self, IWorld& world) = 0;
	};
}
