#include <cstdint>
#include <memory>

#include "polyhook2/Misc.hpp"
#include "polyhook2/PE/IatHook.hpp"

namespace fmod {

std::unique_ptr<PLH::IatHook> g_createsound;
uint64_t g_createsound_cb = 0ull;

using FMOD_RESULT = uint32_t;
using FMOD_SYSTEM = uint64_t;
using FMOD_MODE = uint32_t;
using FMOD_CREATESOUNDEXINFO = uint64_t;
using FMOD_SOUND = uint64_t;

FMOD_RESULT WINAPI pfn_create_sound_orig(FMOD_SYSTEM* system, const char* name_or_data, FMOD_MODE mode, FMOD_CREATESOUNDEXINFO* exinfo, FMOD_SOUND** sound);

FMOD_RESULT WINAPI hooked_create_sound(FMOD_SYSTEM* system, const char* name_or_data, FMOD_MODE mode, FMOD_CREATESOUNDEXINFO* exinfo, FMOD_SOUND** sound) {
    // mode |= 0x00010000;
    mode |= 0x00000200;
    mode |= 0x08000000;
    mode |= 0x02000000;

    return PLH::FnCast(g_createsound_cb, &pfn_create_sound_orig)(system, name_or_data, mode, exinfo, sound);

}

void hook() {

    g_createsound = std::make_unique<PLH::IatHook>(static_cast<std::string>("fmodex64.dll"),
                                        static_cast<std::string>("?createSound@System@FMOD@@QEAA?AW4FMOD_RESULT@@PEBDIPEAUFMOD_CREATESOUNDEXINFO@@PEAPEAVSound@2@@Z"),
                                        std::bit_cast<uint64_t>(&hooked_create_sound),
                                        &g_createsound_cb,
                                        L"");
    g_createsound->hook();

}

}
