/* Normal-build policy identity, separate from the lab rules. Its SHA-256
 * identifies the exact policy text below. Each entry names one release build
 * that two real players ran: docs/COOP_NETPLAY_QUALIFICATION.md. The execution
 * id and BIOS change with the engine pin; qualify the new build before
 * replacing them. Release packaging refuses a stale one. */
#ifndef MMX6_COOP_RELEASE_HOST_PROFILE_H
#define MMX6_COOP_RELEASE_HOST_PROFILE_H
/* The compilers of those two builds. */
#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__) && \
    ((defined(_WIN32) && defined(_WIN64) && defined(__MINGW64__) && \
      __GNUC__ == 15 && __GNUC_MINOR__ == 2 && __GNUC_PATCHLEVEL__ == 0) || \
     (defined(__linux__) && __GNUC__ == 13 && __GNUC_MINOR__ == 3 && __GNUC_PATCHLEVEL__ == 0))
#define MMX6_RELEASE_HOST_COMPILER 1
#else
#define MMX6_RELEASE_HOST_COMPILER 0
#endif
#define MMX6_RELEASE_HOST_REVISION 3u
#define MMX6_RELEASE_HOST_EXECUTION_ID "9801239e2ea565f36feeadca301ae0883ca3b9332e0b11f35853dc39a5a1dce7"
#define MMX6_RELEASE_HOST_BIOS_WORDSUM 0xc4daf192u /* the bundled OpenBIOS */
#if defined(__linux__)
#define MMX6_RELEASE_HOST_PROFILE "mmx6.linux64.enhanced.release"
#define MMX6_RELEASE_HOST_POLICY "mmx6.linux64.enhanced.release/v3;kernel=openbios-compiled;abi=linux-gnu-gcc13.3.0;execution=9801239e2ea565f36feeadca301ae0883ca3b9332e0b11f35853dc39a5a1dce7;cpu=x64-portable-known;fp=2;bios=OPENBIOS:c4daf192;overlays=interpreted-sealed;manifest=sha256-v1;artifact=exact;seats=2;rollback=off;loading=on;renderer=retained-opengl;aspect=4:3;lab=off;debug=off;route=normal"
#define MMX6_RELEASE_HOST_QUALIFICATION_BYTES {0x97,0x92,0xd9,0x29,0x7d,0xb6,0x40,0xd4,0x9a,0x4d,0xa5,0xe2,0x68,0x47,0x40,0x03,0x2f,0x90,0x47,0x07,0x81,0x4c,0x6b,0xe5,0xeb,0x2a,0x24,0x91,0x2a,0x51,0xd4,0x05}
#else
#define MMX6_RELEASE_HOST_PROFILE "mmx6.win64.enhanced.release"
#define MMX6_RELEASE_HOST_POLICY "mmx6.win64.enhanced.release/v3;kernel=openbios-compiled;abi=win64-mingw-gcc15.2.0;execution=9801239e2ea565f36feeadca301ae0883ca3b9332e0b11f35853dc39a5a1dce7;cpu=x64-portable-known;fp=2;bios=OPENBIOS:c4daf192;overlays=interpreted-sealed;manifest=sha256-v1;artifact=exact;seats=2;rollback=off;loading=on;renderer=retained-opengl;aspect=4:3;lab=off;debug=off;route=normal"
#define MMX6_RELEASE_HOST_QUALIFICATION_BYTES {0xde,0x3d,0x8d,0xab,0xaf,0xf7,0xab,0xf0,0xaf,0xf1,0x9e,0xe8,0x5b,0x9c,0x1c,0xa1,0x37,0x54,0xed,0xa2,0x5c,0x78,0xf3,0x95,0x51,0xd5,0x87,0xb7,0x02,0x9d,0x42,0x0f}
#endif
#endif
