#include "skeet/render/frame_runtime.hpp"
#include "skeet/engine/interface_call.hpp"

namespace skeet::ui {
void FrameRuntime::render() { // 43384182..433841C8
    if (shutdown_ || !bridge_.holder || !*bridge_.holder)
        return;
    auto* object = *bridge_.holder;
    engine::invoke<void>(object, 1);
    engine::invoke<void>(object, bridge_.capture_slot);
    if (!shutdown_)
        renderer_.draw();
    engine::invoke<void>(object, bridge_.restore_slot);
    engine::invoke<void>(object, 2);
}
} // namespace skeet::ui
