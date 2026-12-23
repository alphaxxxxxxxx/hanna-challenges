#include <cstdint>

// Hanna's Challenge — v0.1
//
// This is deliberately not wired to Beat Saber hooks yet.
// The exact mod entry-point API must come from the Quest modding template
// selected for Beat Saber 1.40.8. Avoid guessing ABI / hook signatures.

namespace hanna {
    constexpr std::uint32_t kVersionMajor = 0;
    constexpr std::uint32_t kVersionMinor = 1;

    // First milestone: prove that the correct Quest loader can load the mod.
    // Later milestones will add the in-game menu, score simulation,
    // constraint progression, and persistent storage.
}
