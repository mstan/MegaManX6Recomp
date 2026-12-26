# Title tests. Standalone, or part of a -DBUILD_TESTING=ON title build:
#   cmake -S tests -B build/tests -G Ninja && cmake --build build/tests
#   ctest --test-dir build/tests --output-on-failure
# Every tests/test_* file must be registered here or named in the co-op list
# below. Configuration fails for any other, so moving the title's build cannot
# silently drop its tests.
cmake_minimum_required(VERSION 3.20)
project(MegaManX6Tests C CXX)
get_filename_component(MMX6_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(NOT PSXRECOMP_ROOT)
    set(PSXRECOMP_ROOT "${MMX6_ROOT}/psxrecomp" CACHE PATH "Shared PSX engine")
endif()
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()
find_package(Python3 3.11 REQUIRED COMPONENTS Interpreter)
find_package(Threads REQUIRED)
include("${PSXRECOMP_ROOT}/cmake/SharedCoreIntegration.cmake")
if(NOT TARGET recomp-image-core::core)
    psx_shared_core(recomp-image-core)
endif()

set(MMX6_MODS "${MMX6_ROOT}/src/mods")
set(MMX6_CATALOG "${MMX6_ROOT}/mods/preloaded")
set(MMX6_REGISTERED "")

# mmx6_test(<target> <test source> [MODS <title sources>] [ENGINE <engine sources>]
#           [LIBS <libraries>])
function(mmx6_test name source)
    cmake_parse_arguments(T "" "" "MODS;ENGINE;LIBS" ${ARGN})
    list(TRANSFORM T_MODS PREPEND "${MMX6_MODS}/")
    list(TRANSFORM T_ENGINE PREPEND "${PSXRECOMP_ROOT}/runtime/")
    add_executable(${name} "${CMAKE_CURRENT_SOURCE_DIR}/${source}" ${T_MODS} ${T_ENGINE})
    target_include_directories(${name} PRIVATE "${MMX6_MODS}"
        "${PSXRECOMP_ROOT}/runtime/include" "${PSXRECOMP_ROOT}/recompiler/include"
        "${PSXRECOMP_ROOT}/recompiler/lib/toml11")
    target_link_libraries(${name} PRIVATE recomp-mod-core::core ${T_LIBS})
    set(MMX6_REGISTERED ${MMX6_REGISTERED} ${source} PARENT_SCOPE)
endfunction()

mmx6_test(mmx6_adaptive_background_test test_adaptive_background.c)
add_test(NAME mmx6_adaptive_background_test COMMAND mmx6_adaptive_background_test)
mmx6_test(mmx6_widescreen_view_test test_widescreen_view.c)
add_test(NAME mmx6_widescreen_view_test COMMAND mmx6_widescreen_view_test)

# Catalog fixtures resolve every bundled package. The seamless store and the
# diagnostics observer are runtime services, not declarative resolvers.
file(GLOB MMX6_RESOLVERS CONFIGURE_DEPENDS RELATIVE "${MMX6_MODS}" "${MMX6_MODS}/*.cpp")
list(REMOVE_ITEM MMX6_RESOLVERS mmx6_seamless_store.cpp mmx6_diagnostics.cpp)
set(MMX6_PACKAGE_ENGINE src/mod_packages.cpp src/mod_media.cpp src/iso_reader.cpp
    src/disc_path.cpp src/cue_sheet.cpp src/crc32.c src/psx_sha256.c)
mmx6_test(mmx6_tweaks_hooks_test test_mmx6_tweaks_hooks.cpp
    MODS mmx6_tweaks_hooks_resolver.cpp ENGINE ${MMX6_PACKAGE_ENGINE} LIBS recomp-image-core::core)
add_test(NAME mmx6_tweaks_hooks_test COMMAND "./$<TARGET_FILE_NAME:mmx6_tweaks_hooks_test>" "${CMAKE_CURRENT_LIST_DIR}/.."
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:mmx6_tweaks_hooks_test>")
mmx6_test(mmx6_preloaded_mods_test test_preloaded_mods.cpp
    MODS ${MMX6_RESOLVERS} ENGINE ${MMX6_PACKAGE_ENGINE} LIBS recomp-image-core::core)
add_test(NAME mmx6_preloaded_mods_test COMMAND mmx6_preloaded_mods_test "${MMX6_CATALOG}")
mmx6_test(mmx6_disc_identity_test test_disc_identity.cpp
    MODS ${MMX6_RESOLVERS} ENGINE ${MMX6_PACKAGE_ENGINE} LIBS recomp-image-core::core)
add_test(NAME mmx6_disc_identity_test COMMAND mmx6_disc_identity_test "${MMX6_CATALOG}")
mmx6_test(mmx6_seamless_mod_matrix_test test_seamless_mod_matrix.cpp
    MODS ${MMX6_RESOLVERS} ENGINE ${MMX6_PACKAGE_ENGINE} LIBS recomp-image-core::core)
add_test(NAME mmx6_seamless_mod_matrix_test COMMAND mmx6_seamless_mod_matrix_test "${MMX6_CATALOG}")

# Needs the whole runtime (mounted disc, guest RAM) since the resident store
# moved into the engine; it links only against a complete title build.
set(MMX6_RUNTIME_ONLY test_seamless_store.cpp)

mmx6_test(mmx6_startup_log_test test_mmx6_startup_log.cpp MODS mmx6_startup_log.cpp
    LIBS Threads::Threads)
target_compile_definitions(mmx6_startup_log_test PRIVATE MMX6_STARTUP_LOG_TEST=1)
set(MMX6_STARTUP_CASES normal closed unavailable pointer-unavailable)
if(WIN32)
    list(APPEND MMX6_STARTUP_CASES detached null invalid tee detached-pointer-unavailable)
endif()
foreach(MMX6_CASE IN LISTS MMX6_STARTUP_CASES)
    add_test(NAME mmx6_startup_log_${MMX6_CASE}_test COMMAND mmx6_startup_log_test
        "${CMAKE_CURRENT_BINARY_DIR}/startup-${MMX6_CASE}-qa" ${MMX6_CASE})
endforeach()

foreach(MMX6_TOOL release_config edc_ecc)
    add_test(NAME mmx6_${MMX6_TOOL}_test COMMAND "${Python3_EXECUTABLE}"
        "${MMX6_ROOT}/tools/test_${MMX6_TOOL}.py")
endforeach()

add_test(NAME mmx6_mod_hook_sites_test COMMAND "${Python3_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/test_mod_hook_sites.py")
list(APPEND MMX6_REGISTERED test_mod_hook_sites.py)

# The normal-session catalog a release ships. It offers its pinned build only,
# built by a qualified compiler, and never from a developer or lab build.
foreach(MMX6_CASE enabled debug lab wrong-contract pgxp)
    set(MMX6_TARGET mmx6_release_host_profile_${MMX6_CASE}_test)
    mmx6_test(${MMX6_TARGET} test_mmx6_coop_release_host_profile.c
        ENGINE src/netplay_host_profile.c src/psx_sha256.c)
    target_include_directories(${MMX6_TARGET} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    set(MMX6_OFFER 0)
    if(MMX6_CASE STREQUAL "enabled")
        set(MMX6_OFFER MMX6_RELEASE_HOST_COMPILER)
    endif()
    target_compile_definitions(${MMX6_TARGET} PRIVATE MMX6_HOST_LAB_EXPECT_OFFER=0
        MMX6_RELEASE_HOST_EXPECT_OFFER=${MMX6_OFFER}
        "MMX6_BUNDLED_BIOS=\"${PSXRECOMP_ROOT}/bios/openbios.bin\""
        MMX6_ENABLE_LOOPBACK_HOST_LAB=$<STREQUAL:${MMX6_CASE},lab>
        MMX6_ENABLE_PORTABLE_CPU_HOST_LAB=$<STREQUAL:${MMX6_CASE},lab>
        $<$<NOT:$<STREQUAL:${MMX6_CASE},debug>>:PSX_NO_DEBUG_TOOLS>
        $<$<STREQUAL:${MMX6_CASE},wrong-contract>:MMX6_HOST_LAB_TEST_BAD_EXECUTION=1>
        $<$<STREQUAL:${MMX6_CASE},pgxp>:PSX_PGXP=1>)
    add_test(NAME ${MMX6_TARGET} COMMAND ${MMX6_TARGET})
endforeach()

# Other co-op, replay and host-lab fixtures lost their registration in the same move
# (8923897). They return together with the co-op rework.
file(GLOB MMX6_COOP_PENDING CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/test_coop_*" "${CMAKE_CURRENT_SOURCE_DIR}/test_mmx6_coop_*")
list(APPEND MMX6_COOP_PENDING test_workspace.h test_mmx6_input_capture.cpp
    test_mmx6_input_replay.cpp test_mmx6_native_replay.cpp test_mmx6_replay_legacy.cpp)

file(GLOB MMX6_TEST_FILES CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/test_*")
list(REMOVE_ITEM MMX6_TEST_FILES ${MMX6_REGISTERED} ${MMX6_COOP_PENDING}
    ${MMX6_RUNTIME_ONLY})
if(MMX6_TEST_FILES)
    message(FATAL_ERROR "Unregistered title tests: ${MMX6_TEST_FILES}")
endif()
