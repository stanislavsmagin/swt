#include "Game/Core/Common/Types.hpp"

#include "ViewState.hpp"

#include <algorithm>
#include <utility>

namespace sw::app
{
    void ViewState::beginTick(const std::uint64_t tick)
    {
        _tick = tick;
        _tickEvents.clear();
        for (auto& unit: _units)
        {
            unit.attackedThisTick = false;
        }
    }


    void ViewState::update(const core::EventMapCreated& event)
    {
        record("MAP_CREATED width=" + std::to_string(event.width) + " height=" + std::to_string(event.height));
        _map = MapView{event.width, event.height};
    }

    void ViewState::update(const core::EventUnitSpawned& event)
    {
        record("UNIT_SPAWNED unitId=" + std::to_string(event.unitId) + " unitType=" + event.unitType + " x=" + std::to_string(event.x) + " y=" + std::to_string(event.y));
        _units.push_back(UnitView{event.unitId, event.unitType, event.x, event.y, std::nullopt, false});
    }

    void ViewState::update(const core::EventUnitMoved& event)
    {
        record("UNIT_MOVED unitId=" + std::to_string(event.unitId) + " x=" + std::to_string(event.x) + " y=" + std::to_string(event.y));
        if (auto* unit = findUnitView(event.unitId))
        {
            unit->x = event.x;
            unit->y = event.y;
        }
    }

    void ViewState::update(const core::EventUnitAttacked& event)
    {
        record("UNIT_ATTACKED attackerUnitId=" + std::to_string(event.attackerUnitId) +
               " targetUnitId=" + std::to_string(event.targetUnitId) +
               " damage=" + std::to_string(event.damage) +
               " targetHp=" + std::to_string(event.targetHp));
        if (auto* unit = findUnitView(event.targetUnitId))
        {
            unit->hp = event.targetHp;
            unit->attackedThisTick = true;
        }
    }

    void ViewState::update(const core::EventUnitDied& event)
    {
        record("UNIT_DIED unitId=" + std::to_string(event.unitId));
        if (auto* unit = findUnitView(event.unitId))
        {
            unit->hp = 0;
        }
    }

    void ViewState::update(const core::EventMarchStarted& event)
    {
        record("MARCH_STARTED unitId=" + std::to_string(event.unitId) +
            " x=" + std::to_string(event.x) +
            " y=" + std::to_string(event.y) +
            " targetX=" + std::to_string(event.targetX)
            + " targetY=" + std::to_string(event.targetY));
        if (auto* unit = findUnitView(event.unitId))
        {
            unit->onMarch = true;
        }
    }

    void ViewState::update(const core::EventMarchEnded& event)
    {
        record("MARCH_ENDED unitId=" + std::to_string(event.unitId) + " x=" + std::to_string(event.x) + " y=" + std::to_string(event.y));
        if (auto* unit = findUnitView(event.unitId))
        {
            unit->onMarch = false;
        }
    }

    void ViewState::update(const core::EventUnitAbilityUsed& event)
    {
        record("UNIT_ABILITY_USED abilityUnitId=" + std::to_string(event.abilityUnitId) + " abilityName=" + event.abilityName);
    }

    void ViewState::update(const core::EventEffectApplied& event)
    {
        record("EFFECT_APPLIED unitId=" + std::to_string(event.unitId) + " sourceUnitId=" + std::to_string(event.sourceUnitId) + " effect="
               + event.effect + " duration=" + std::to_string(event.duration));
    }

    void ViewState::update(const core::EventEffectExpired& event)
    {
        record("EFFECT_EXPIRED unitId=" + std::to_string(event.unitId) + " effect=" + event.effect);
    }

    void ViewState::update(const core::EventSimulationEnded&)
    {
        _isFinished = true;
    }


    void ViewState::record(std::string line)
    {
        _tickEvents.push_back(std::move(line));
    }

    UnitView* ViewState::findUnitView(const core::UnitId id)
    {
        const auto it = std::find_if(_units.begin(), _units.end(), [id](const UnitView& unit) { return unit.id == id; });
        return it != _units.end() ? &*it : nullptr;
    }
}
