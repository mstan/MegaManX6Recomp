#pragma once
/* The original Mega Man X6 (USA, v1.1) files the bundled packages depend on.
 * A package targets the files it hooks, patches or reads instead of one disc
 * image, so any image with the same game data works. ROCK_X6.BIN and ROCK_X6.DAT
 * also carry their first sector: disc_user operations address the disc by
 * sector. tools/tweaks_native_psxmod.py holds the same values for the package
 * generators; test_preloaded_mods.cpp checks every manifest against them. */
#include "mod_packages.h"

#include <initializer_list>
#include <string>

namespace mmx6 {

constexpr const char* kProgram = "SLUS_013.95";      /* boot program */
constexpr const char* kOverlays = "ROCK_X6.BIN";     /* stage and menu programs */
constexpr const char* kData = "ROCK_X6.DAT";         /* stage, object, picture and sound data */

inline const PSXRecompV4::DiscFileIdentities& original_files() {
    static const PSXRecompV4::DiscFileIdentities files = {
        {kProgram, {"dd4bea378ac7ad5266d9b44f779097f3bbfe473eac31703566dec5495e6a1046"}},
        {kOverlays, {"55b03e4ecc13d6110ff300f80b7000b0f97234e19f1b846aa2b885eece30d80f", 211185}},
        {kData, {"03c0c927194a0c8321ae207707abd5fc662bb13aa80c26145ee363cc716c2c9a", 211998}},
    };
    return files;
}

/* The target names exactly these original files and no whole-image or loose
 * executable identity. */
inline bool targets_files(const PSXRecompV4::ModTarget& target,
                          std::initializer_list<const char*> names) {
    if (!target.exe_sha256.empty() || !target.disc_sha256.empty() ||
        target.disc_files.size() != names.size()) return false;
    for (const char* name : names) {
        const auto found = target.disc_files.find(name);
        const auto& expected = original_files().at(name);
        if (found == target.disc_files.end() || found->second.sha256 != expected.sha256 ||
            found->second.lba != expected.lba) return false;
    }
    return true;
}

}  // namespace mmx6
