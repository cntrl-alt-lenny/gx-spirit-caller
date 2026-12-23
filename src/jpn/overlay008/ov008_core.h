/* Every entry is byte-PROVEN under the build.ninja ov008 cflags vs the delinked gap .o (direct-mwcc;
 * bl/pool reloc modulo). Per-pick gate = EUR objdiff 100%; the brain runs the 3-region SHA1 on merge.
 *
 * ov008 shares sinks with prior overlays: func_0201e564 / func_02006e00
 * (command-record, cf. ov006), func_020371b8 (status/notify, cf. ov000/ov004).
 */
#ifndef OV008_CORE_H
#define OV008_CORE_H

/* --- dominant globals (cached-base; byte-proven offsets) ---------------- */

/* *data_ov008_021b25ec -> the ov008 "scene/state" object (int* to a struct).
 * Proven fields (byte offsets): +16 a sub-object, +92 / +104 status flags,
 * +108 a handle. Read via a cached base: `Obj *o = *(Obj**)data_..._021b25ec;`*/
extern char data_ov008_021b25ec[];

/* data_ov008_021b2680 / 021b2684 — parallel stride-52 row arrays (a pair; the
 * second is base+4). row[idx] at byte idx*52. */
extern char data_ov008_021b2680[];
extern char data_ov008_021b2684[];

/* other recurring globals (roles TBD as the wave proves them) */
extern char data_ov008_021b2660[];   /* most-referenced (24x) */
extern char data_ov008_021b2cc4[];   /* 17x */
extern char data_ov008_021b2b60[];   /* config struct; u16 at +90 (021ac4b0) */
extern char data_ov008_021b2ca0[];   /* 13x */
extern char data_ov008_021b2ca8[];
extern char data_ov008_021b2670[];

/* --- sinks the reachable cohort leans on (extern, already named) -------- */
/* func_0201e564 / func_02006e00 — command-record build/commit (cf. ov006).
 * func_020371b8(id,a1,a2,a3) — status/notify (cf. ov000/ov004).
 * func_02005d90 / MIi_CpuCopy16 / MIi_CpuClearFast — VRAM helpers.
 * _s32_div_f — signed divide (write `/` or `%`). func_0201d428 — record alloc.
 * func_ov008_021aa3c0 — 32-bit popcount leaf (called by the stride-52 family).
 * func_ov008_021aecd8 / 021aed30 — sibling helpers (call 021aa460). */


/* Proven this wave:
 *  - *021b25ec scene object: fields +0(f0), +4(f4), +16(f16 sub-obj), +12(f12
 *    handle/state), +92/+104 status flags, +108 handle. Some callers RE-READ
 *    *021b25ec each access (do NOT cache) — caching adds a callee-saved push.
 *  - 021b2680 / 021b2684 stride-52 row pair; 021b2670 stride-52 rows.
 *  - 021b2cc4 +168 u16 count, +4 u16 mode; 021b2b60 +90 u16 (clamped to 6).
 *  - func_ov008_021aa460(idx) = popcount(row27a0[idx]) + popcount(row27a4[idx]).
 *    021aa3c0 IS a 32-bit popcount (HIGH-mask form) — DEFERRED as a mask-
 *    scheduling near-miss (27v27, same class as ov000 021ab0d0). */

/* Families banked (recipes proven this wave):
 *  - GUARDED-CALL / DISPATCH: `o=*021b25ec; if(o->fN) sink(o->fM);` and the
 *    `if(f()!=0 && a0) g(); h();` short-circuit chain (021b2120/b1dd0/b1f04/
 *    b2078). gotcha: a TERMINAL `if(cond) f();` may compile to popeq-return
 *    where the orig branch-skips (021b20dc 1-insn near-miss).
 *  - SCAN-LOOP: `for(i;26){k=25-i; if(540(k)){sum-=540(k); if(thr>=sum)return
 *    k;}}` — declare the loop counter BEFORE the accumulator to match reg
 *    numbering (021aecd8/aed30; the latter returns thr-sum).
 *  - INIT-SEQUENCE: chained `g(f(...), ..)` + a small `for(i;6) init(i+1,tbl)`
 *    (021aed88).
 *  - CLAMP+SCALE+MLA: `v=u16; if(v>N)v=N; r=C/(int)(v<<1); sink(a0*(r<<1)
 *    +r-K, ..)` — v UNSIGNED so the clamp is `movhi` not `movgt` (021ac4b0;
 *    021afb08 is a 30v30 scheduling sibling).
 *  - RANGE-MAP div-by-const: `if(x<A)0; else if(x>=B)hi; else (x-A)*(k+1)/63` —
 *    HOIST `x-A` above the branches; mwcc regenerates the /63 magic (021abf8c).
 *  - STRIDE-52 ROW-CLEAR: `for(i;26){row->u16 -= 540(i); zero fields; row+=52;}`
 *    (021aa820). */




#endif /* OV008_CORE_H */
