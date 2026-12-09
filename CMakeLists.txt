cmake_minimum_required(VERSION 3.15)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD 11)

project(dnperf)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_FLAGS "-O3 -flto=full -falign-functions=32 -falign-loops=32 -msse2 -mbranches-within-32B-boundaries -fuse-ld=lld -fno-common -fno-record-gcc-switches -pthread -DNDEBUG -static -fomit-frame-pointer -fno-exceptions -fno-asynchronous-unwind-tables -fno-unwind-tables -fdata-sections -ffunction-sections")
set(CMAKE_CXX_FLAGS "-O3 -flto=full -falign-functions=32 -falign-loops=32 -mbranches-within-32B-boundaries -msse2 -fuse-ld=lld -fno-common -fno-record-gcc-switches -pthread -DNDEBUG -static -fvisibility=hidden -fvisibility-inlines-hidden -fomit-frame-pointer -fno-rtti -fdata-sections -ffunction-sections")

set(LIBDEFLATE_BUILD_SHARED_LIB "Build the shared library" OFF)
set(LIBDEFLATE_COMPRESSION_SUPPORT "Support compression" OFF)
set(LIBDEFLATE_GZIP_SUPPORT "Support the gzip format" OFF)
set(LIBDEFLATE_BUILD_GZIP "Build the libdeflate-gzip program" OFF)

# Disable other architectures
set(ASMJIT_NO_FOREIGN TRUE)
set(ASMJIT_NO_AARCH64 TRUE)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -femulated-tls -pthread -falign-functions=32 -falign-loops=32")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -femulated-tls -pthread -falign-functions=32 -falign-loops=32")
  set(LLVM_MINGW_LD_FLAGS "-Wl,--disable-reloc-section -Wl,--gc-sections -Wl,--icf=all")
endif()

set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} ${LLVM_MINGW_LD_FLAGS}")

# CXX with -fno-builtin have a heap corruption:
# Found the issue: std::thread(MainThread).detach();
add_library(dnperf SHARED
            src/main.cpp
            src/mem.hpp
            src/proxy.cpp
            src/proxy.hpp
            src/proxy.def
            src/patches.cpp
            src/patches.hpp
            src/dxport.cpp
            src/dxport.hpp
            src/createfile.cpp
            src/createfile.hpp
            src/sleep.cpp
            src/sleep.hpp
            src/io.cpp
            src/io.hpp
            src/getenv.cpp
            src/getenv.hpp
            # src/dbgdmp.cpp
            # src/dbgdmp.hpp
            src/shadowfixes.cpp
            src/shadowfixes.hpp
            src/socket.cpp
            src/socket.hpp
            src/classhook.cpp
            src/classhook.hpp
            src/shadowobj.cpp
            src/shadowobj.hpp
            src/fmod.cpp
            src/fmod.hpp
            src/wrap.cpp
            src/guildmark.cpp
            src/guildmark.hpp
            src/nanfix.cpp
            src/nanfix.hpp
            src/texbypass.cpp
            src/texbypass.hpp
            src/assembly/inlasm.hpp
            src/stringsimd/strcasecmp.cpp
            src/stringsimd/strcasecmp.hpp
            src/stringsimd/strlen.hpp
            src/stringsimd/strcmp.cpp
            src/stringsimd/strcmp.hpp
            src/stringsimd/strstr.cpp
            src/stringsimd/strstr.hpp
            src/stringsimd/strchr.cpp
            src/stringsimd/strchr.hpp
            src/stringsimd/strrchr.cpp
            src/stringsimd/strrchr.hpp
            src/stringsimd/strhook.cpp
            src/stringsimd/strhook.hpp
            src/stringsimd/memcmp.hpp
            src/stringsimd/memcpy.cpp
            src/stringsimd/memcpy.hpp)

set(pattern16 "${CMAKE_CURRENT_SOURCE_DIR}/lib/pattern16")
set(polyhook "${CMAKE_CURRENT_SOURCE_DIR}/lib/polyhook")
set(dxmath "${CMAKE_CURRENT_SOURCE_DIR}/lib/DirectXMath")
set(dx9math "${CMAKE_CURRENT_SOURCE_DIR}/lib/DX9SDK")
set(deflate "${CMAKE_CURRENT_SOURCE_DIR}/lib/libdeflate")
set(cpuid "${CMAKE_CURRENT_SOURCE_DIR}/lib/libcpuid")

add_subdirectory(${pattern16})
add_subdirectory(${polyhook})
add_subdirectory(${dxmath})
add_subdirectory(${deflate})
add_subdirectory(${cpuid})

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_compile_options(dnperf PRIVATE -Wall -Wuse-after-free=3 -Wextra -Wshadow -Wnon-virtual-dtor -Wpedantic -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual -Wpedantic -Wconversion -Wsign-conversion -Wmisleading-indentation -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wnull-dereference -Wuseless-cast -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough -Weffc++)
endif()
# remove warnings for third party libraries
target_compile_options(PolyHook_2 PRIVATE -w)
target_compile_options(asmjit PRIVATE -w)
target_compile_options(asmtk PRIVATE -w)
target_compile_options(Zycore PRIVATE -w)
target_compile_options(Zydis PRIVATE -w)
target_compile_options(cpuid PRIVATE -w)

target_include_directories(dnperf SYSTEM PRIVATE ${pattern16})
target_include_directories(dnperf SYSTEM PRIVATE ${polyhook})
target_include_directories(dnperf SYSTEM PRIVATE ${dxmath})
target_include_directories(dnperf SYSTEM PRIVATE ${dx9math})
target_include_directories(dnperf SYSTEM PRIVATE ${deflate})
target_include_directories(dnperf SYSTEM PRIVATE ${cpuid})

target_link_libraries(dnperf PRIVATE PolyHook_2)
target_link_libraries(dnperf PRIVATE netapi32)
target_link_libraries(dnperf PRIVATE d3dx9)
target_link_libraries(dnperf PRIVATE winmm)
target_link_libraries(dnperf PRIVATE dbghelp)
target_link_libraries(dnperf PRIVATE libdeflate_static)
target_link_libraries(dnperf PRIVATE Synchronization)
target_link_libraries(dnperf PRIVATE cpuid)

target_link_options(dnperf PRIVATE
  -fuse-ld=lld
  -Wl,--pdb=
  -Wl,/DEBUG:full,/DEBUG:nodwarf
  -Wl,-s
)

set_target_properties(dnperf PROPERTIES
    COMPILE_FLAGS "-g -gcodeview"
    PDB_NAME "dnperf"
)
target_link_libraries(dnperf PRIVATE "-Wl,--wrap=strlen")
target_link_libraries(dnperf PRIVATE "-Wl,--wrap=strcmp")
target_link_libraries(dnperf PRIVATE "-Wl,--wrap=memcmp")

# rename dll
set_target_properties(dnperf PROPERTIES PREFIX "")
set_target_properties(dnperf PROPERTIES OUTPUT_NAME "netapi32")

set(dll_path "${CMAKE_CURRENT_BINARY_DIR}/netapi32.dll")
set(zip_path "${CMAKE_CURRENT_BINARY_DIR}/dnperf.zip")

add_custom_command(TARGET dnperf POST_BUILD COMMAND llvm-strip -s ${dll_path})
add_custom_command(TARGET dnperf POST_BUILD COMMAND tar -a -c -f ${zip_path} ${dll_path})
