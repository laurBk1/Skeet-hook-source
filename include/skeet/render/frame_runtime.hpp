#pragma once
#include "backend_container.hpp"

namespace skeet::ui {
// Steam changes the CD3D9Renderer vtable independently of the D3D9 device ABI.
struct OverlayBridge {
    void** holder;
    std::uint32_t capture_slot, restore_slot;
};
class FrameRuntime {
public:
    FrameRuntime(RendererContainer& renderer, OverlayBridge render_bridge,
                 const volatile std::uint32_t& shutdown) noexcept
        : renderer_(renderer), bridge_(render_bridge), shutdown_(shutdown) {}
    void render(); // 43384182
private:
    RendererContainer& renderer_;
    OverlayBridge bridge_;
    const volatile std::uint32_t& shutdown_;
};
} // namespace skeet::ui
