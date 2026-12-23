/* Every entry below is byte-PROVEN: compiled under the build.ninja ov000 cflags and byte-compared vs
 * the delinked gap .o (direct-mwcc; bl/pool reloc modulo). Per-pick gate = EUR objdiff 100%; the brain
 * runs the 3-region SHA1 on merge.
 *
 * ⚠️ ov000 shares a base address with ov002 (overlay-swap; CLAUDE.md). Checked
 * this wave: NO ov000-unmatched func sits at an ov002 func address, and no
 * dotted/alias symbols in ov000 symbols.txt — gotcha 18 does not bite the
 * current cohort. BUT a few callees are dsd placeholders `func_ov000_…_unk`
 * (e.g. 021b0a4c_unk, 021b10e4_unk): those are the overlay-overlap-zone
 * cross-calls — extern + bl-reloc still matches, but flag if one needs a body.
 */
#ifndef OV000_CORE_H
#define OV000_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

/* --- dominant globals (byte-proven offsets) ---------------------------- */

/* The "active object" pointer: *data_ov000_021c7300 is an int* to a big struct.
 * Proven fields (int indices): [9] flags, [12..14] live (x,y,z), [33..35] prev
 * snapshot, [54..56] delta, [72] derived; a u16 status at byte +0x13e (318).
 * Used by 021aa7b8 / 021aa978 / 021aa8ec (the set-object-params family).      */
extern char data_ov000_021c7300[];   /* int** -> active object */

/* Big config struct (byte offsets): +0x1ac(428) active flag, +0x20c(524),
 * +0x2a4(676) mode-bits word (mask 0x807fffff, set bit23/bit25), +0x2a8(680),
 * +0x2ac(684), +0x2b0(688) packed config. Used by 021adabc/af334/af304/ada90. */
extern char data_ov000_021c74ac[];
extern char data_ov000_021c74e4[];   /* parallel config: +0x174(372) callback fp, +0x264(612) base */
extern char data_ov000_021c7690[];   /* a subsystem-state flag (021aec0c) */

struct Ov000Row { char pad0[12]; unsigned b12 : 8; unsigned : 24; char pad16[28]; };  /* stride 44 */
extern struct Ov000Row data_ov000_021c7450[];

/* --- main-arm9 sinks the reachable cohort leans on (extern, already named) -
 * func_0201d4dc (VRAM offset by mode), MIi_CpuClearFast (VRAM clear), func_0201d460,
 * func_0201eee8 (flush deferred), func_02001e3c (idle query), VEC_Distance,
 * func_021aa700/_021aa4d8/_021aa7f4 (object helpers), func_021ac6fc, func_021ad384. */


/* More proven fields (byte offsets, decimal):
 *  - *021c7300 active object: signed 4-bit facing field at +320 (021aa760/
 *    021aa700); a (dx,dy,z) short triple at +0x24 & +0x30 (021aa940); u16
 *    status at +318 (021aa700, written 0xffff).
 *  - 021c74ac config: two signed 4-bit nibbles packed in the low byte of word
 *    +4 (021ac754); the +676 mode word also carries a 4-bit facing sub-field
 *    in bits[3:0] (021ae548).
 *  - 021c74e4 config: 8-bit field at bit23 of +620, +628 bit0 RMW, +368
 *    callback fp (021ad308/021af28c); 021c74b4 +44 8-bit field (021af390).
 *  - Display MMIO: regs +0x00 (3-bit field [15:13], 021ab394) and +0x50
 *    (bits[7:6], 021ab770 near-miss) of engines 0x04000000 / 0x04001000.       */

/* Sinks recovered this wave (signatures byte-proven via the call sites):
 *  - func_020371b8(int id, int a1, int a2, int a3)  status/notify; a1 conv. -1
 *    (mwcc derives -1 as (56-57) reusing the id reg). (021ae548, 021ae10c.)
 *  - NNS_G2dInitImageProxy(void*) / NNS_G2dInitImagePaletteProxy(void*)    scratch-record init.
 *  - int func_0201eebc(int)                          maps a 5-bit field.
 *  - func_0201edc8(int,int,int,void*,int)            5-arg (5th on the stack).
 *  - Task_InvokeLocked(int)                          locked-task dispatch.
 *    (the five above: orchestrator 021ac948.)                                 */






 *  - command-record builders: 021ad660/021ad8dc (0x27c clone pair, dual record
 *    + MMIO + packs), 021abd50, 021af5e0 — dedicated RE.                     */


#endif /* OV000_CORE_H */
