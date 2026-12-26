# Co-op release qualification

The normal online profile in `src/mods/mmx6_coop_release_host_profile.h` names
one exact release build for each platform. The engine refuses online play for
every other build. The loopback lab profiles are separate and never ship.

After a new engine pin or a change to compiled title code, run two players of
the finished package on each platform before changing the catalog.

## Revision 3, 2026-12-26

Version 1.3.13 refused to start online. Its catalog still named the 1.3.12 build:
Clang 22.1.8, another engine identity, and the bundled OpenBIOS before it was
re-pinned (checksum `c4daeb88`, now `c4daf192`). Linux had no entry at all.

`mmx6.win64.enhanced.release` and `mmx6.linux64.enhanced.release` now name
execution identity
`9801239e2ea565f36feeadca301ae0883ca3b9332e0b11f35853dc39a5a1dce7`
(psxrecomp `52cf6c05`). Each platform's finished release package was run as two
hidden players on one computer, delay-sync, input delay 2, ordinary player
route, keyboard input only, different inputs for each player:

| Package | Compiler | Ticks | Digest sets compared | Mismatches |
| --- | --- | --- | --- | --- |
| Windows ZIP, run 1 | MinGW GCC 15.2.0 | 19136 | 599 | 0 |
| Windows ZIP, run 2 | MinGW GCC 15.2.0 | 22400 | 701 | 0 |
| Linux AppImage (WSL Ubuntu) | GCC 13.3.0 | 11744 | 368 | 0 |

A set holds the core digest and its eleven parts; both players log one every 32
ticks. The engine also exchanges the core digest of every tick and reported no
difference in any run. X and Zero played the first section of the intro stage:
down the ladder and on to x 4871 (Windows run 2) and x 4667 (Linux); run 2 also
passed through a death of both players and a restart. No run cleared the stage.
Two computers, the online lobby and a match between Windows and Linux were not
run.
