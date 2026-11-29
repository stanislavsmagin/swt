#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>

namespace sw::core
{
	using UnitId = std::uint32_t;
	using Tick = std::uint64_t;

	struct Position
	{
		std::uint32_t x{};
		std::uint32_t y{};

		friend bool operator==(const Position& a, const Position& b) = default;
	};

	struct Size
	{
		std::uint32_t width{};
		std::uint32_t height{};

		friend bool operator==(const Size& a, const Size& b) = default;
	};

	// anchor — точка привязки: левая верхняя клетка области.
	struct Rect
	{
		Position anchor{};
		Size size{};

		friend bool operator==(const Rect& a, const Rect& b) = default;

		static Rect cell(const Position position)
		{
			return Rect{.anchor = position, .size = {1, 1}};
		}

		bool contains(const Position position) const
		{
			return position.x >= anchor.x && position.y >= anchor.y && position.x - anchor.x < size.width
				   && position.y - anchor.y < size.height;
		}

		bool contains(const Rect& other) const
		{
			return other.anchor.x >= anchor.x && other.anchor.y >= anchor.y
				   && std::uint64_t{other.anchor.x} - anchor.x + other.size.width <= size.width
				   && std::uint64_t{other.anchor.y} - anchor.y + other.size.height <= size.height;
		}

		bool intersects(const Rect& other) const
		{
			return std::uint64_t{anchor.x} < std::uint64_t{other.anchor.x} + other.size.width
				   && std::uint64_t{other.anchor.x} < std::uint64_t{anchor.x} + size.width
				   && std::uint64_t{anchor.y} < std::uint64_t{other.anchor.y} + other.size.height
				   && std::uint64_t{other.anchor.y} < std::uint64_t{anchor.y} + size.height;
		}

		std::optional<Rect> shifted(const std::int32_t dx, const std::int32_t dy) const
		{
			const auto x = std::int64_t{anchor.x} + dx;
			const auto y = std::int64_t{anchor.y} + dy;
			if (x < 0 || y < 0)
			{
				return std::nullopt;
			}
			return Rect{.anchor = {static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y)}, .size = size};
		}
	};

	struct Range
	{
		std::uint32_t min{};
		std::uint32_t max{};

		friend bool operator==(const Range& a, const Range& b) = default;

		bool contains(const std::uint32_t value) const
		{
			return value >= min && value <= max;
		}
	};

	namespace details
	{
		inline std::uint32_t axisGap(
				const std::uint32_t aMin,
				const std::uint32_t aLength,
				const std::uint32_t bMin,
				const std::uint32_t bLength)
		{
			const auto aLast = std::uint64_t{aMin} + aLength - 1;
			const auto bLast = std::uint64_t{bMin} + bLength - 1;
			if (bMin > aLast)
			{
				return static_cast<std::uint32_t>(bMin - aLast);
			}
			if (aMin > bLast)
			{
				return static_cast<std::uint32_t>(aMin - bLast);
			}
			return 0;
		}

		inline std::uint32_t gapX(const Rect& a, const Rect& b)
		{
			return axisGap(a.anchor.x, a.size.width, b.anchor.x, b.size.width);
		}

		inline std::uint32_t gapY(const Rect& a, const Rect& b)
		{
			return axisGap(a.anchor.y, a.size.height, b.anchor.y, b.size.height);
		}
	}

	inline std::uint32_t distance(const Rect& a, const Rect& b)
	{
		return std::max(details::gapX(a, b), details::gapY(a, b));
	}

	inline std::pair<std::uint32_t, std::uint32_t> getStepScore(const core::Rect& from, const core::Rect& to)
	{
		const auto dx = core::details::gapX(from, to);
		const auto dy = core::details::gapY(from, to);
		return {std::max(dx, dy), dx + dy};
	}
}
