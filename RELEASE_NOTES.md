# v1.3.14

- Online co-op starts again. Version 1.3.13 refused every online match.
- Online co-op also starts on Linux now.

Memory cards are kept. Save states from older versions do not load. Co-op
remains experimental; both players need the same build and the same disc image.

---

# v1.3.13

- Mods work with any copy of the game whose program and game data are original.
  They used to accept one exact disc image. If a mod cannot be used, a message
  now says why instead of the game closing.
- In Widescreen, bosses wait until you enter their room.
- Launcher and engine are up to date.

Memory cards are kept. Save states from older versions do not load. Co-op
remains experimental; both players need the same build and the same disc image.

---

# v1.3.12-alpha

Widescreen is easier to find from Display settings: Open in Mods selects the
existing Widescreen feature directly. Display appears first in Mods, and the
optional Show X6 Tweaks control keeps its larger catalog easy to browse.
Existing mod selections remain saved.

This release uses the shared Windows/Linux packaging flow and the host-native
BIOS executive. Native event waits preserve interrupt and current-build state
continuations. Native memory-card progress and player settings remain separate
from disposable, build-specific save states.

Fresh installations retain adaptive widescreen and enabled diagnostic recording.
Saved choices take precedence. Co-op remains experimental; network peers must
use the same exact build and its qualified simulation profile.

---

# v1.3.9-alpha-playtest

This release corrects opening-stage co-op effects, actor visibility and camera
recovery.

- Keep shared stage actors active for either living view during native hit
  stops and nonfatal damage.
- Project Zero's weapon and landing effects at their original world positions,
  with native enemy hit and destruction feedback.
- Preserve each character's own HUD while the surviving partner continues.
- Restore camera history through boss-door scenes and native retries.
- Include actors that use the early native offscreen classifier in the second
  living view.

Fresh installations retain adaptive widescreen defaults. Native memory-card
saves and existing settings are preserved. Co-op remains experimental; both
netplay peers must use this exact build.

---

# v1.3.8-alpha-playtest

This release improves local co-op presentation and native enemy interactions.

- Keep the two-pane layout active through gameplay and shared screens. The
  shared-camera option displays the same scene in both panes.
- Continue refreshing both local views while a partner departs and returns.
- Cull distant world actors and effects against each local viewport before
  submitting their sprites.
- Retain per-player attack tokens for ordinary enemies so one saber swing
  cannot apply damage repeatedly on successive frames.
- Preserve defeated enemy placements while either active view owns the area,
  and allow native respawning after both views leave.

Fresh installations retain adaptive widescreen defaults. Native memory-card
saves and existing settings are preserved. Co-op remains experimental; both
netplay peers must use this exact build.

---

# v1.3.7-alpha-playtest

This release improves independent co-op cameras, native scene transitions and
shared interactions.

- Keep each camera stable throughout item healing, reploid rescues and armor
  Giga attacks, including native hold and recovery frames.
- Cull distant player bodies and armor against the current private viewport.
- Use both living views for original opening-stage and Yammark placements.
- Keep nearby partners in native door traversal and publish live private views
  through following dialogue and boss introductions.
- Let either character board armor capsules after dialogue, and preserve the
  native checkpoint's authored arrival direction.

Fresh installations retain adaptive widescreen defaults. Native memory-card
saves and existing settings are preserved. Co-op remains experimental; both
netplay peers must use this exact build.

---

# v1.3.6-alpha-playtest

This playtest release improves local co-op presentation and opening-stage
streaming.

- Both private HUDs show the shared life count.
- Opening-stage enemies and foreground scenery remain visible to either
  living player's camera.
- The selected split layout stays visible during the first stage images,
  resizing and native retries.

Fresh installations retain adaptive widescreen defaults. Existing settings and
native memory-card saves are preserved. Co-op remains experimental, and both
netplay peers must use the same build.

---

# v1.3.5-alpha-playtest

This playtest package includes cumulative co-op corrections for native doors,
dialogue, mounts, hazards and visual effects. It also corrects shared palette
publication for dialogue portraits loaded by the guest player.

- Independent views use each character's native HUD and palette, including
  survivor states. Native Zero saber visibility follows its owning view.
- Both players have independent native pause menus and equipment selection;
  private cameras remain stable through the shared resume fade.
- Adaptive widescreen is enabled for fresh installations. Saved display choices
  are retained.
- Developer checkpoint, damage-protection and test controls are excluded.
- CD Speed and host-paced Fast Loading remain excluded.
- Native memory-card saves and player settings are not bundled or replaced.

Co-op remains experimental. Broader campaign and remote netplay coverage is
still in progress; this package is intended for additional gameplay testing.
Both netplay peers must use this exact build.

---

# Mega Man X6 release notes

## v1.3.4-alpha — shared optimization release

Fresh settings enable Internal Resolution at 4x. The Mods selector offers 1x through 32x; saved choices are preserved, and GPU texture and memory limits still apply. Disabling the mod selects native resolution.

This build includes the combined qualified engine optimizations and uses the shared release pipeline with selective runtime PGO. CD Speed and Fast Loading packages are excluded. Existing memory cards remain supported.

Automated gameplay validation for this release batch is limited to Ape Escape and Tomba 2. The other titles use build and package checks followed by owner visual approval; no per-title performance gain is claimed.

# v1.3.3-alpha: audited native execution

Select the audited native SDK frame wait. Move the existing X6 native services onto the modern framework SDK while retaining co-op and Seamless Loading. Regenerate original-disc overlays for ABI 35. Intro gameplay, movement, jump and current-build save/load pass with DualShock input. Three production comparisons observed a median 24.6% reduction in process CPU per frame for the wait package under background load; no full-game or cross-build netplay compatibility is claimed.

# v1.3.2-alpha

The host can now select **Lobby → Mods → Seamless Loading** for both netplay
peers. Disc resources are prepared in host memory and served through native
loading callbacks, preserving normal gameplay and audio pacing. Guests follow
the host's choice without replacing their saved offline mod preferences.
Both peers must use this build; loading selections and fingerprints are checked
before starting the session.

- Fixed **4:3 / 16:9 / 21:9** netplay views remain under **Settings → Display →
  Netplay aspect**. The host chooses the view; wide modes use the enhanced
  renderer and anchor both native HUDs. Adaptive resizing is excluded.
- The deprecated host-paced Fast Loading and CD Speed mods remain absent.
- The README now showcases actual X + Zero co-op screenshots and ALPHA status.
- Includes current game master and latest framework master, including the
  audio buffer target correction. The release config enables loading negotiation
  and the package parity check now guards that setting.

The X + Zero co-op mod remains **Experimental 0.0.1**. Basic netplay has limited runtime coverage. The negotiated loading selection has focused runtime checks
and a production build; accelerated netplay loads have not had an additional
playtest campaign. Existing campaign/Internet/rematch limitations remain.
**v1.2.0 remains the stable release.**

---

# v1.3.1-alpha

Fixes repeated ?Player has joined? notices in LAN/Direct IP lobby chat. Periodic
JOIN refresh packets still update the guest's seat, BIOS, memory-card offer,
and endpoint; chat announces a new arrival once and allows a new notice after
leaving and rejoining. Both modern and legacy LAN clients are covered.

Includes all v1.3.0-alpha features and the current master baseline with
Seamless Loading. The X + Zero co-op mod remains Experimental 0.0.1.

Basic two-player netplay received limited runtime validation in v1.3.0-alpha.

The owner confirmed basic two-player netplay gameplay in v1.3.0-alpha.
Separate-machine Internet, rematch, and full-campaign reliability remain
outside the completed automated checks. v1.2.0 remains the stable release.

---

# v1.3.0-alpha

This Windows x64 prerelease introduces experimental simultaneous X + Zero
co-op, locally or through delay-based netplay. The bundled co-op mod remains
Experimental 0.0.1 and is disabled by default for local play.

The build includes default-on Seamless Loading for local play: disc archives are
prepared in host memory and reused for stage/area loads through the game's
native installation callbacks, preserving normal gameplay and audio pacing.
Netplay currently uses the synchronized disc-loading path.

## Playing together

- For local play, enable **X + Zero Co-op** in Mods and assign P1 and P2 in the
  launcher. P1 controls X; P2 controls Zero. Release builds require distinct
  physical controllers; controller plus keyboard is supported.
- For netplay, use identical builds, the supported USA v1.1 disc, and OpenGL.
  Select your local input on the P1/Netplay controller card, then host or join
  through Netplay. Co-op is enabled automatically for both peers.
- Netplay offers fixed 4:3, 16:9, and 21:9 views. The wide views use the enhanced
  renderer, including extended scenery/enemy visibility and both native HUDs.
  The host chooses the view before the session; adaptive resizing is excluded.
- Players have separate health, weapons, and native character progression,
  with one shared life pool. A surviving player continues after their partner
  dies. P2 can hold Select for 1.5 seconds to leave and tap Select to return
  with retained health; death prevents rejoining until a stage/team respawn.
- Native door/dialogue handling, pause/Sub Tank ownership, collectible ownership,
  Reploid rescue, Zero arrival animations, and independent pit deaths are included.
  Zero is reserved for P2 and omitted from P1's unit-selection menu.

OpenBIOS is bundled and selected by default. Netplay skips the BIOS shell
animation. Standard memory-card saves remain supported; co-op uses isolated
save storage. This package contains no game disc, retail BIOS, or player saves.

## Validation and limitations

Local co-op has limited runtime validation. Two peers on one Windows PC

Local co-op has owner playtest coverage. Two private peers on one Windows PC
passed transported P1/P2 movement, P2 leave/rejoin health retention, enhanced
16:9 scenery/enemy visibility, and both native HUDs. All 373 shared checksum
checkpoints matched in the refreshed development build. This does not establish
Internet, separate-machine, rematch, or full-campaign reliability.

- Co-op requires OpenGL, a fresh boot, and rewind disabled. Co-op save states,
  rewind, and rollback are not supported; netplay uses delay synchronization.
- Campaign-specific transitions, progression/report behavior, mod combinations,
  Internet latency/loss, and longer sessions still need testing.
- Zero's HUD badge currently uses the resident blue palette.
- Existing widescreen limitations include authored gaps in Amazon Forest and
  incomplete coverage of the combined rain/darkness mask.

The source is pinned to the co-op framework and launcher branches. The package
includes source provenance, license notices, an audited native overlay cache,
and the fallback overlay toolchain. v1.2.0 remains the stable release.

---

# v1.2.0

Game-code sprite and scrolling-background interpolation above 60 Hz, with stable HUD and current animation cells. Includes the current audited adaptive-widescreen renderer and object activation/retention bounds so visible scenery loads before entering the view. Keeps encounter and script-controller activation guards.

Enable the frame-rate and widescreen enhancements in Mods. Native game timing remains unchanged. These are playable preview builds; full-game completion is not recertified.

---

# MegaManX6Recomp v1.2.0-rc2

This Windows validation candidate includes the adaptive widescreen integration
and the Weapon Center / Ilumina rendering fixes, plus fullscreen and launcher
improvements from rc1. The latest stable release
remains v1.1.0. A full playthrough has not been recertified for this candidate.

## Changes

- Windows borderless fullscreen uses a desktop-sized window without switching
  display modes. Exclusive fullscreen remains a separate option, including
  after reopening the launcher.
- The launcher remembers its resized dimensions across launches and fits them
  to the display's scaling and work area. Hotkey settings remain scrollable
  when the window is small.
- Release packaging checks its framework and output paths and includes
  `BUILD_PROVENANCE.json`, preventing a stale development cache from silently
  selecting an older framework worktree.
- Optional widescreen now offers Adaptive, 16:9, 21:9, and 32:9, in that order.
  Adaptive follows the window's aspect ratio. Enable it in Mods; it is off by
  default.
- Extended enemy spawning and culling, Ride Armor visibility, moving trash
  blocks, and Recycle Lab background coverage into the widened view.
- Integrated the supporting framework changes, including fixes for crashes
  during mod activation and renderer transitions.
- Kept Ilumina's sprite parts aligned in both phases, including wide views.
  Weapon Center's backdrop stays centered with the boss and reflects its
  original panorama to cover the extra width without exposing an atlas gutter.
- Aligned release overlay compilation hooks with the development configuration
  and rebuilt the original-disc native overlay cache for this exact build.

## Performance revalidation requested

GitHub issues #31 (Ilumina's second phase) and #32 (intro-stage enemies) remain
open. Current tests with Ultimate X in Ilumina's second phase and active intro
encounters ran near 60 FPS on the validation machine using NVIDIA OpenGL.
Those results do not establish performance on the Intel hardware in the reports.

If you reported either slowdown, please retry this candidate and report the
encounter, renderer, supersampling, enabled mods, CPU/GPU, and observed FPS.

Issue #22's savestate failure was not reproduced: 132 save/load operations
across 11 locations and a separate 20-minute active session with F7-menu saves
and loads passed. Please report the exact stage, BIOS and settings if it
persists. Issue #2's flashing on the reported 360 Hz display and issue #1's
Steam Deck Gaming Mode controller selection/rumble need hardware revalidation;
they are not certified resolved by the local tests.

## Compatibility and known limitations

Standard PS1 memory-card saves remain supported. Back up your saves before
testing. Old savestates are not guaranteed to load across this framework update;
load from your memory card and create new states in this version.

Rare exposed gaps and local pillarboxing in Amazon Forest are accepted
widescreen limitations. The experimental combined rain/darkness mask also has
remaining limitations. These do not block this candidate.

This is a Windows-only candidate. The package includes OpenBIOS and its MIT
notice, the launcher, bundled mods, a freshly audited overlay cache, and the
overlay toolchain. Your legally obtained game disc is still required. It does
not include a game disc, retail BIOS, or save data.
