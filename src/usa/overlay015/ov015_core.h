/* ov015 is singleton-dominated (like ov005) — small dispatchers / accessors / predicates over two
 * central state objects, NOT a clone-family state machine like ov006.
 *
 * Dominant state objects (the central structs the cohort reads):
 *   data_ov015_021b5d24 (18 refs) — base/table holder (+0xa78 table, +0xa7c base)
 *   data_ov015_021b5d08 (17 refs) — companion flags (+0xa94 guard)
 */
#ifndef OV015_CORE_H
#define OV015_CORE_H

extern char data_ov015_021b5d24[];
extern char data_ov015_021b5d08[];

/* _s32_div_f is mwcc's SIGNED DIVMOD runtime: quotient in r0, REMAINDER in r1.
 * Write the C `/` and `%` operators; the compiler calls it. */

/* Picks (all <0x80 singletons except the 0x78 dispatch clone pair):
 *  - 021b5954 init+return-self · 021b2af8 register-2-callbacks.
 *  - 021b2a08 / 021b2a80: 8-case VRAM-bank selectors (jump table, tail-call per
 *    case) — clone pair differing only in the 8 dispatched helpers.
 *  - 021b34d0 cell-addr resolve (two guards → base + table[idx*4]); BIND the
 *    multiply-referenced struct base (021b5d24) to a `char *cell` local so it
 *    loads once up front (else it loads late → reg mismatch).
 *  - 021b30f0 load-rect+seed · 021b3428 printer-config (the +0x5c attr 4-bit
 *    field reads as `((unsigned)h<<22)>>28`; the data_02104e6c channel is the
 *    `unsigned :3` bitfield).
 *  - 021b33cc scroll-advance · 021b22f4/021b228c/021b2390 interp (clamp +
 *    span*(pos-lo)/(hi-lo) via the divmod quotient; 021b228c uses a 1-bit
 *    dirty-flag bitfield struct so the test compiles to `lsl#31;lsr#31`).
 *  - 021b3478 build-2-printers (stack cfg) · 021b35c4 run-width (uses the divmod
 *    REMAINDER: `w += n - (w%n)` via the long-long trick above).
 *  - 021b588c text-job teardown (guarded frees over both structs).
 */

/* Picks:
 *  - 021b3070 scroller constructor (open stream, seed window geometry, derive
 *    the +0x64 row count); the orig CONSTANT-FOLDS `o[0x5a]-o[0x56]` (just-stored
 *    0xc0/0) to the literal 0xc0 — write the literal `0xc0 / ...`.
 *  - 021b4628 / 021b45b0 fade-out / fade-in tickers (decrement +0x28, push the
 *    31-step `level*31/scale` brightness via G2x_SetBlendAlpha_, blank/release at 0).
 *    Siblings differing only in the 4th/5th G2x_SetBlendAlpha_ arg order + the tail.
 *  - 021b3514 cell blit (table lookup → build glyph on a stack printer → blit).
 *  - 021b2f28 two-field status redraw (open temp render per field, blit, free).
 */

#endif /* OV015_CORE_H */
