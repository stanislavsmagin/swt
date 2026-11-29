#include "Map.hpp"

#include <stdexcept>
#include <string>

namespace sw::core
{
	Map::Map(const Size size) :
			_area{.anchor = {0, 0}, .size = size}
	{
		if (size.width == 0 || size.height == 0)
		{
			throw std::runtime_error("Map size must be positive");
		}
		_cells.resize(std::size_t{size.width} * size.height);
	}

	bool Map::isFree(const Rect& area, const std::optional<UnitId> except) const
	{
		if (!contains(area))
		{
			return false;
		}
		bool free = true;
		forEachCell(area, [&](const std::size_t i) { free = free && (!_cells[i] || _cells[i] == except); });
		return free;
	}

	void Map::occupy(const Rect& area, const UnitId id)
	{
		if (!isFree(area, id))
		{
			throw std::logic_error("Cannot occupy area by unit " + std::to_string(id));
		}
		forEachCell(area, [&](const std::size_t i) { _cells[i] = id; });
	}

	void Map::release(const Rect& area, const UnitId id)
	{
		if (!contains(area))
		{
			throw std::logic_error("Released area is outside the map");
		}
		forEachCell(
				area,
				[&](const std::size_t i)
				{
					if (_cells[i] != id)
					{
						throw std::logic_error("Cell is not occupied by unit " + std::to_string(id));
					}
				});
		forEachCell(area, [&](const std::size_t i) { _cells[i].reset(); });
	}

	std::size_t Map::index(const Position position) const
	{
		return std::size_t{position.y} * _area.size.width + position.x;
	}
}
