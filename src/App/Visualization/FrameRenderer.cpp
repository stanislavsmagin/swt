#include "FrameRenderer.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace sw::app
{
	namespace
	{
		constexpr std::size_t CellWidth = 3;
		constexpr std::string_view EmptyCell = ".";
		constexpr char CrowdedMark = '+';
		constexpr const char* ColumnGap = "    ";

		char getTypeLetter(const UnitView& unit)
		{
			return unit.type.empty() ? '?' : static_cast<char>(unit.type.front());
		}

		// Два символа: буква типа и id. Если id не помещается в одну цифру — '#'.
		std::string getUnitSymbol(const UnitView& unit)
		{
			const char idMark = unit.id < 10 ? static_cast<char>('0' + unit.id) : '#';
			return {getTypeLetter(unit), idMark};
		}

		// Несколько юнитов в клетке: '+' и их количество.
		std::string getCrowdedSymbol(const std::uint32_t count)
		{
			return {CrowdedMark, count < 10 ? static_cast<char>('0' + count) : '#'};
		}

		std::string padRight(std::string text, const std::size_t width)
		{
			if (text.size() < width)
			{
				text.append(width - text.size(), ' ');
			}
			return text;
		}

		std::vector<std::string> renderField(const ViewState& state, const FrameLimits limits)
		{
			const auto& map = *state.map();
			const auto columns = std::min(map.width, limits.maxColumns);
			const auto rows = std::min(map.height, limits.maxRows);

			std::vector<std::vector<std::string>> cells(rows, std::vector<std::string>(columns));
			std::vector<std::vector<std::uint32_t>> counts(rows, std::vector<std::uint32_t>(columns, 0));

			for (const auto& unit : state.units())
			{
				if (unit.x >= columns || unit.y >= rows)
				{
					continue;
				}
				if (unit.hp && unit.hp == 0)
				{
					continue;
				}
				auto& count = counts[unit.y][unit.x];
				++count;
				cells[unit.y][unit.x] = count == 1 ? getUnitSymbol(unit) : getCrowdedSymbol(count);
			}

			std::vector<std::string> fieldLines;
			fieldLines.reserve(rows);
			for (const auto& row : cells)
			{
				std::string line;
				line.reserve(columns * CellWidth);
				for (const auto& cell : row)
				{
					line += padRight(cell.empty() ? std::string(EmptyCell) : cell, CellWidth);
				}
				fieldLines.push_back(std::move(line));
			}
			return fieldLines;
		}

		std::vector<std::string> renderLegend(const ViewState& state)
		{
			std::size_t typeMaxWidth = 0;
			for (const auto& unit : state.units())
			{
				typeMaxWidth = std::max(typeMaxWidth, unit.type.size());
			}

			std::vector<std::string> legendLines;
			legendLines.reserve(state.units().size());

			for (const auto& unit : state.units())
			{
				std::string line = padRight(std::string(1, getTypeLetter(unit)) + std::to_string(unit.id), 5);
				line += padRight(unit.type, typeMaxWidth + 2);
				line += padRight("(" + std::to_string(unit.x) + "," + std::to_string(unit.y) + ")", 10);
				line += "hp " + (unit.hp ? std::to_string(*unit.hp) : std::string("?"));
				if (unit.attackedThisTick)
				{
					line += " [attacked]";
				}
				if (unit.onMarch)
				{
					line += " [on_march]";
				}
				if (unit.hp && unit.hp == 0)
				{
					line += " [dead]";
				}
				legendLines.push_back(std::move(line));
			}
			return legendLines;
		}
	}

	std::string renderFrame(const ViewState& state, const FrameLimits limits)
	{
		std::string frame = "Tick " + std::to_string(state.tick());

		const auto& map = state.map();
		if (map && (map->width > limits.maxColumns || map->height > limits.maxRows))
		{
			frame += "   (showing " + std::to_string(std::min(map->width, limits.maxColumns)) + "x"
					 + std::to_string(std::min(map->height, limits.maxRows)) + " of " + std::to_string(map->width) + "x"
					 + std::to_string(map->height) + ")";
		}
		frame += "\n";

		for (const auto& event : state.tickEvents())
		{
			frame += " " + event + "\n";
		}
		frame += "\n";

		if (!map)
		{
			frame += "Map is not created yet\n";
			return frame;
		}

		const auto field = renderField(state, limits);
		const auto legend = renderLegend(state);
		const std::size_t fieldWidth = field.empty() ? 0 : field.front().size();

		for (std::size_t i = 0; i < std::max(field.size(), legend.size()); ++i)
		{
			std::string line = padRight(i < field.size() ? field[i] : std::string{}, fieldWidth);
			if (i < legend.size())
			{
				line += ColumnGap + legend[i];
			}
			while (!line.empty() && line.back() == ' ')
			{
				line.pop_back();
			}
			frame += line + "\n";
		}
		return frame;
	}
}
