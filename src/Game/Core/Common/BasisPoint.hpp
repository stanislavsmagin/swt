#pragma once

#include <cstdint>

namespace sw::core
{
	class BasisPoint
	{
	public:
		static constexpr std::int64_t Scale = 10000;

		constexpr BasisPoint() = default;

		static constexpr BasisPoint fromInt(const std::int64_t value)
		{
			return BasisPoint(value * Scale);
		}

		static constexpr BasisPoint fromPercent(const std::int64_t percent)
		{
			return BasisPoint(percent * (Scale / 100));
		}

		static constexpr BasisPoint fromPermille(const std::int64_t permille)
		{
			return BasisPoint(permille * (Scale / 1000));
		}

		constexpr std::int64_t raw() const
		{
			return _raw;
		}

		constexpr std::int64_t floor() const
		{
			return floorDiv(_raw);
		}

		constexpr BasisPoint operator-() const
		{
			return BasisPoint(-_raw);
		}

		friend constexpr BasisPoint operator+(const BasisPoint a, const BasisPoint b)
		{
			return BasisPoint(a._raw + b._raw);
		}

		friend constexpr BasisPoint operator*(const BasisPoint a, const BasisPoint b)
		{
			return BasisPoint(floorDiv(a._raw * b._raw));
		}

		constexpr BasisPoint& operator+=(const BasisPoint other)
		{
			return *this = *this + other;
		}

		friend constexpr bool operator>(const BasisPoint a, const BasisPoint b)
		{
			return a._raw > b._raw;
		}

		friend constexpr bool operator<(const BasisPoint a, const BasisPoint b)
		{
			return a._raw < b._raw;
		}

	private:
		std::int64_t _raw{};

		constexpr explicit BasisPoint(const std::int64_t raw) :
				_raw(raw)
		{}

		static constexpr std::int64_t floorDiv(const std::int64_t value)
		{
			return value / Scale - (value % Scale < 0 ? 1 : 0);
		}
	};
}
