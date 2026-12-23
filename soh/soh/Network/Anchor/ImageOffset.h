#pragma once
#include <cstdint>

namespace AnchorImage {
// The offset of a pointer into the game's executable, if it points into it
bool ToOffset(const void* address, uint64_t* offset);
// The pointer for an offset from another player's game, or nullptr if it's outside this game's executable
const void* FromOffset(uint64_t offset);
} // namespace AnchorImage
