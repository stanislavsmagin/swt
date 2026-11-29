#pragma once

#include "Game/Core/Combat/DamageOptions.hpp"

#include <stdexcept>

namespace sw::core
{
	enum class StatName
	{
		PhysicalDamageDealtFlat,
		PhysicalDamageDealtPercent,
		PhysicalDamageTakenFlat,
		PhysicalDamageTakenPercent,
		PoisonDamageDealtFlat,
		PoisonDamageDealtPercent,
		PoisonDamageTakenFlat,
		PoisonDamageTakenPercent,
	};

	constexpr StatName damageDealtFlat(const DamageType type)
	{
		switch (type)
		{
			case DamageType::Physical: return StatName::PhysicalDamageDealtFlat;
			case DamageType::Poison: return StatName::PoisonDamageDealtFlat;
		}
		throw std::invalid_argument("Unknown damage type");
	}

	constexpr StatName damageDealtPercent(const DamageType type)
	{
		switch (type)
		{
			case DamageType::Physical: return StatName::PhysicalDamageDealtPercent;
			case DamageType::Poison: return StatName::PoisonDamageDealtPercent;
		}
		throw std::invalid_argument("Unknown damage type");
	}

	constexpr StatName damageTakenFlat(const DamageType type)
	{
		switch (type)
		{
			case DamageType::Physical: return StatName::PhysicalDamageTakenFlat;
			case DamageType::Poison: return StatName::PoisonDamageTakenFlat;
		}
		throw std::invalid_argument("Unknown damage type");
	}

	constexpr StatName damageTakenPercent(const DamageType type)
	{
		switch (type)
		{
			case DamageType::Physical: return StatName::PhysicalDamageTakenPercent;
			case DamageType::Poison: return StatName::PoisonDamageTakenPercent;
		}
		throw std::invalid_argument("Unknown damage type");
	}
}
