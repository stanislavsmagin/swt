#pragma once

#include "Game/Core/Common/Types.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace sw::core
{
	class Map final
	{
	private:
		Rect _area;
		std::vector<std::optional<UnitId>> _cells;

	public:
		explicit Map(Size size);

		Size size() const
		{
			return _area.size;
		}

		bool contains(const Position position) const
		{
			return _area.contains(position);
		}

		bool contains(const Rect& area) const
		{
			return _area.contains(area);
		}

		bool isFree(const Rect& area, std::optional<UnitId> except = std::nullopt) const;

		void occupy(const Rect& area, UnitId id);

		void release(const Rect& area, UnitId id);

	private:
		std::size_t index(Position position) const;

		template <class TFunc>
		void forEachCell(const Rect& area, TFunc&& func) const
		{
			for (auto y = area.anchor.y; y - area.anchor.y < area.size.height; ++y)
			{
				for (auto x = area.anchor.x; x - area.anchor.x < area.size.width; ++x)
				{
					func(index({x, y}));
				}
			}
		}
	};
}
