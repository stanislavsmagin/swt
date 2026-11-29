#include "FrameRenderer.hpp"
#include "Visualizer.hpp"

#include <chrono>
#include <thread>
#include <variant>

namespace sw::app
{
    namespace
    {
        constexpr std::chrono::milliseconds FrameDelay{1000};
    }

    Visualizer::Visualizer(std::ostream& out) : _out(out)
    {
    }

    void Visualizer::onEvent(const core::Tick tick, const core::Event& event)
    {
        if (_tick != tick)
        {
            if (_tick)
            {
                render(true);
            }
            _state.beginTick(tick);
            _tick = tick;
        }

        std::visit([&](const auto& e) { _state.update(e); }, event);

        if (_state.isFinished())
        {
            render(false);
        }
    }

    void Visualizer::render(const bool withDelay) const
    {
        _out << renderFrame(_state) << '\n' << std::flush;
        if (withDelay)
        {
            std::this_thread::sleep_for(FrameDelay);
        }
    }
}
