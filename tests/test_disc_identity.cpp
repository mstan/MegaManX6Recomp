/* Every bundled package must target the original files it depends on, never one
 * disc image: an image with the same game data is accepted whatever its movies,
 * music or error-correction bytes hold, and a changed program or data file is
 * refused with its name. */
#include "mmx6_disc_identity.h"
#include "mod_packages.h"
#include "test_workspace.h"

#include <filesystem>
#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

using namespace PSXRecompV4;
constexpr const char* kGameId = "SLUS-01395";
/* Another image with equal game data: its digest must not matter. */
const std::string kOtherImage(64, '7');
constexpr uint64_t kSector = 2048;

struct Range { const char* path; uint64_t lba, size; };
constexpr Range kFiles[] = {
    {mmx6::kProgram, 210930, 522240},
    {mmx6::kOverlays, 211185, 1665024},
    {mmx6::kData, 211998, 50913280},
};
/* The hooks and general-foundations packages grow ROCK_X6.DAT: they rewrite its
 * size in the root directory record and place data in the ZNULL.DAT padding
 * after it. Both ranges are covered by the expected bytes or expected hash of
 * each operation, so the packages do not require the whole padding file. */
constexpr Range kGuardedOnly[] = {
    {"root directory", 22, 2048},
    {"ZNULL.DAT", 236858, 37044000},
};

int fail(const std::string& message) {
    std::cerr << "FAIL: " << message << "\n";
    return 1;
}
void no_op_plugin() {}

template <size_t N>
const char* holding(const Range (&ranges)[N], uint64_t begin, uint64_t size) {
    for (const auto& range : ranges)
        if (begin >= range.lba * kSector && begin + size <= range.lba * kSector + range.size)
            return range.path;
    return nullptr;
}

std::string errors_of(const ModResolution& plan) {
    std::string text;
    for (const auto& error : plan.errors) text += error + "; ";
    return text;
}

/* Empty when every disc operation lies in a file its package declares. */
std::string undeclared(ModPackageManager& manager, const ModResolution& plan) {
    const auto check = [&](const std::string& id, ModPatchTarget target, uint64_t location,
                           uint64_t size, bool guarded) -> std::string {
        if (target == ModPatchTarget::MainExe) return {};
        const std::string at = id + " at disc_user " + std::to_string(location);
        if (target != ModPatchTarget::DiscUser) return at + " is not a disc_user operation";
        if (!guarded) return at + " has no expected data";
        if (holding(kGuardedOnly, location, size)) return {};
        const char* path = holding(kFiles, location, size);
        if (!path) return at + " is outside the known files";
        const auto* package = manager.selected_package(id);
        if (!package || !package->targets.front().disc_files.count(path))
            return at + " changes " + path + ", which the package does not declare";
        return {};
    };
    for (const auto& write : plan.writes) {
        const auto message = check(write.package_id, write.target, write.location,
                                   write.expected.size(), !write.expected.empty());
        if (!message.empty()) return message;
    }
    for (const auto& overlay : plan.overlays) {
        const auto message = check(overlay.package_id, overlay.target, overlay.location,
                                   overlay.payload.size(), !overlay.expected_sha256.empty());
        if (!message.empty()) return message;
    }
    return {};
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 2) return fail("expected the preloaded mods root");
    std::error_code ec;
    const auto root = reserve_test_workspace("mmx6-disc-identity", ec);
    if (root.empty()) return fail("could not reserve catalog copy: " + ec.message());
    std::filesystem::copy(argv[1], root, std::filesystem::copy_options::recursive, ec);
    if (ec) return fail("could not stage catalog copy: " + ec.message());

    ModPackageManager manager{root};
    std::string error;
    if (!manager.scan(&error) || !manager.load_state(&error)) return fail(error);
    mod_clear_plugins_for_tests();
    std::set<std::string> plugins;
    for (const auto& [id, versions] : manager.packages()) {
        const auto* package = manager.selected_package(id);
        if (!package) return fail(id + " has no selected version");
        if (package->targets.size() != 1) return fail(id + " must have one target");
        const auto& target = package->targets.front();
        if (!target.disc_sha256.empty()) return fail(id + " is tied to one disc image");
        /* Release installs carry no loose executable to measure. */
        if (!target.exe_sha256.empty()) return fail(id + " is tied to a loose executable");
        if (!target.disc_files.count(mmx6::kProgram)) return fail(id + " does not name the program");
        for (const auto& [path, identity] : target.disc_files) {
            const auto known = mmx6::original_files().find(path);
            if (known == mmx6::original_files().end() ||
                known->second.sha256 != identity.sha256 || known->second.lba != identity.lba)
                return fail(id + " has a wrong identity for " + path);
        }
        for (const auto& plugin : package->plugins) plugins.insert(plugin.id);
    }
    for (const auto& id : plugins)
        if (!mod_register_activation_plugin(id, no_op_plugin))
            return fail("could not register plugin " + id);

    /* Enable the whole catalog, dropping only what refuses to combine, so every
     * package's identity is judged in real plans. */
    const auto resolve = [&](const DiscFileIdentities& files) {
        return manager.resolve(kGameId, "", kOtherImage, false, files);
    };
    std::set<std::string> covered;
    size_t features = 0, operations = 0;
    for (const auto& [id, versions] : manager.packages()) {
        const auto* package = manager.selected_package(id);
        for (const auto& feature : package->features) {
            const bool was = feature.default_enabled;
            if (!manager.set_feature_enabled(id, feature.id, true, &error)) return fail(error);
            auto plan = resolve(mmx6::original_files());
            std::vector<std::pair<std::string, std::string>> extra;
            const std::string needs = "requires enabled package ";
            const std::string text = errors_of(plan);
            if (const size_t at = text.find(needs); at != std::string::npos) {
                const auto begin = at + needs.size();
                const std::string dependency = text.substr(begin, text.find(';', begin) - begin);
                if (const auto* other = manager.selected_package(dependency))
                    for (const auto& f : other->features) extra.emplace_back(dependency, f.id);
                for (const auto& [p, f] : extra) manager.set_feature_enabled(p, f, true, &error);
                plan = resolve(mmx6::original_files());
            }
            if (!plan.ok)
                return fail(id + "/" + feature.id + " is refused on another image with equal data: " +
                            errors_of(plan));
            if (const auto message = undeclared(manager, plan); !message.empty())
                return fail(feature.id + ": " + message);
            operations += plan.writes.size() + plan.overlays.size();
            ++features;

            /* A different file must refuse the package that names it. */
            if (covered.insert(id).second) {
                for (const auto& [path, identity] : package->targets.front().disc_files) {
                    auto changed = mmx6::original_files();
                    changed[path].sha256 = std::string(64, 'a');
                    const auto refused = resolve(changed);
                    if (refused.ok || errors_of(refused).find(path) == std::string::npos)
                        return fail(id + " must refuse a changed " + path + " by name");
                    auto missing = mmx6::original_files();
                    missing.erase(path);
                    if (resolve(missing).ok) return fail(id + " must refuse a missing " + path);
                    if (identity.lba < 0) continue;
                    auto moved = mmx6::original_files();
                    ++moved[path].lba;
                    const auto shifted = resolve(moved);
                    if (shifted.ok || errors_of(shifted).find(path) == std::string::npos)
                        return fail(id + " must refuse a moved " + path + " by name");
                }
            }
            for (const auto& [p, f] : extra) manager.set_feature_enabled(p, f, false, &error);
            if (!manager.set_feature_enabled(id, feature.id, was, &error)) return fail(error);
        }
    }
    if (covered.size() != manager.packages().size()) return fail("a package was not checked");
    std::cout << "PASS: " << covered.size() << " packages and " << features
              << " features accept another image with equal data (" << operations
              << " operations inside declared files)\n";
    return 0;
}
