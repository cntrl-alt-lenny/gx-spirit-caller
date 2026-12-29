#include "../game/display_tables.h"

/* gTextPalette -- 16-colour RGB555 palette ramp (32 bytes, 4-aligned).
 *
 * Copied whole (never indexed) into DS palette RAM by 27 independent
 * call sites across 14 modules (main + 13 overlays), every one loading
 * this base address with a hardcoded length of exactly 0x20 into one of
 * three copy helpers (MIi_CpuCopyFast / GXS_LoadBGPltt / GX_LoadBGPltt),
 * confirmed by relocs.txt to target only the base address (no embedded
 * pointers, no sub-offset access). Values decode to a clean 16-step
 * black-to-white RGB555 grayscale ramp. Matches the exact type/idiom of
 * the immediately-adjacent, already-shipped sibling gStoryMenuWindowPalette
 * (const unsigned short[16]), confirmed consumed the identical way.
 */

const unsigned short gTextPalette[16] = {
    0x0000, 0x0842, 0x1084, 0x18c6, 0x2108, 0xa94a, 0x318c, 0x39ce,
    0x4210, 0x4a52, 0x52b4, 0x5af6, 0x6338, 0x6b7a, 0x73bc, 0xffff,
};
