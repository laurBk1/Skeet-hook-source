#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace skeet::engine {
struct OverlayBuildIdentity {
    std::uint32_t nt_offset, timestamp, image_size, checksum, renderer_field, capture_slot, restore_slot;
};
inline OverlayBuildIdentity require_overlay_build_identity(const std::byte* base) {
    const auto read = [&](std::size_t offset) {
        std::uint32_t value;
        std::memcpy(&value, base + offset, sizeof value);
        return value;
    };
    if (!base || (read(0) & 0xFFFF) != 0x5A4D)
        throw std::runtime_error("Invalid Steam overlay DOS header");
    const auto nt = read(0x3C);
    if ((nt != 0x128 && nt != 0x130) || read(nt) != 0x4550)
        throw std::runtime_error("Unsupported Steam overlay PE32 header layout");

    constexpr OverlayBuildIdentity builds[] = {
        {0x130, 0x6AF24B4E, 0x190000, 0x16A236, 0xA4, 10, 11},
        {0x130, 0x6AF66EF3, 0x190000, 0x169F3A, 0xA4, 10, 11},
        {0x128, 0x6B29A187, 0x15C000, 0x138960, 0x1F14, 21, 22},
    };
    const auto timestamp = read(nt + 8);
    const auto size = read(nt + 0x50);
    const auto checksum = read(nt + 0x58);
    for (const auto& build : builds)
        if (nt == build.nt_offset && timestamp == build.timestamp &&
            size == build.image_size && checksum == build.checksum)
            return build;

    char message[160];
    std::snprintf(message, sizeof message,
                  "Unsupported Steam overlay build: timestamp 0x%08X, size 0x%X, checksum 0x%08X",
                  timestamp, size, checksum);
    throw std::runtime_error(message);
}
}
