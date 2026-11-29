#pragma once

namespace sw::core
{
	enum class DamageType
	{
		Physical,
		Poison,
	};

	struct DamageOptions
	{
		DamageType type{};
	};
}
