// Where a pointer into the game's own executable sits in it. Every copy of the same build has the same layout, so an
// offset names the same data (a cutscene script, say) in each player's game, wherever the OS loaded it.
#include "ImageOffset.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace AnchorImage {

static uintptr_t ModuleOf(const void* address) {
#ifdef _WIN32
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)address, &module)) {
        return 0;
    }
    return (uintptr_t)module;
#else
    Dl_info info;
    if (dladdr(address, &info) == 0) {
        return 0;
    }
    return (uintptr_t)info.dli_fbase;
#endif
}

static uintptr_t Base() {
    static uintptr_t base = ModuleOf((const void*)&ModuleOf);
    return base;
}

bool ToOffset(const void* address, uint64_t* offset) {
    uintptr_t base = Base();
    if (address == nullptr || base == 0 || ModuleOf(address) != base) {
        return false;
    }
    *offset = (uint64_t)((uintptr_t)address - base);
    return true;
}

const void* FromOffset(uint64_t offset) {
    uintptr_t base = Base();
    if (base == 0 || offset == 0 || offset > 0x40000000) {
        return nullptr;
    }
    const void* address = (const void*)(base + (uintptr_t)offset);
    return ModuleOf(address) == base ? address : nullptr;
}

} // namespace AnchorImage
