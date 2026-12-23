/* Direct-mwcc per-pick gate (EUR objdiff 100%); the brain runs the 3-region SHA1 on merge. Own
 * src/overlay005/ + ov005 delinks.txt + this header.
 *
 * Shared sinks (already named in main): func_02006e00 / Task_InvokeLocked
 * (command-record/task), MIi_CpuClearFast (VRAM clear), _s32_div_f (signed divide
 * lookup), func_0202c06c (glyph), func_0201eee8 (flush).
 */
#ifndef OV005_CORE_H
#define OV005_CORE_H

/* globals proven as the wave finds them (cached-base mandatory) */
extern char data_ov005_021b1d6c[];
extern char data_ov005_021b1d4c[];
extern char data_ov005_021b16e8[];  /* fn-ptr dispatch table */
extern char data_ov005_021b1510[];  /* glyph default code (021af76c) */
/* data_02104e6c: shared main-arm9 global mode object; the low 3 bits of word[1]
 * are the "channel" (read via an `unsigned :3` bitfield → lsl#29/lsr#29). The
 * +0x5c attribute halfword carries a 4-bit field at bit 6 (read via the int
 * expression `((unsigned)h << 22) >> 28`). Both recur across the overlay. */
extern struct { int w0; unsigned chan : 3; } data_02104e6c;


/* Picks (all <0x98 singletons — ov005 has NO clone families):
 *  - 021ace2c: teardown sequence (capture primary result, run secondary, then
 *    disable two channel pairs). - 021ac8d4: linear search of the +0x60 array
 *    (stride 0x10), live count re-read each step, return index or -1.
 *  - 021aadc8: endpoint-pair interpolate; the (sub,scale,add) tail is
 *    DUPLICATED per branch (write each branch self-contained, do not share).
 *  - 021aaecc: command-buffer bind; the +0xc cursor RELOADS o[1] (`*(o[1]+8)`)
 *    rather than reusing the just-stored buf reg; load the task slot into a
 *    temp before the (count+1)*2 arg so the ldr sequences before the shift.
 *  - 021ac87c: clamp = min(layout_count, (height_span)/16). The +0x5c 4-bit
 *    field → `((unsigned)h<<22)>>28`; `/16` matches mwcc's signed-div idiom as
 *    written; the min MUST be `int r=d; if(x<=d) r=x; return r;` (a ternary
 *    flips the incumbent register). - 021ac95c: scroll-begin guard; reuses the
 *    021ac87c + 021ab028 shapes; bind func result to a temp (`int y=f(); d=x-y-1`)
 *    so the subtract chain keeps the call-result register.
 *  - 021abd24: window-clear loop; reuse the `x` PARAM in place as lo
 *    (`int hi=x+w; x-=0x10;`) so lo keeps x's register and hi gets a fresh one.
 *
 * These flipped 021ac87c/021ac95c/021abd24 to 100%.
 */

#endif /* OV005_CORE_H */
