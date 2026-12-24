/* Buying card packs uses GraphicsLoad_Run and Task_Invoke for graphics commands. */
#ifndef OV008_CORE_H
#define OV008_CORE_H

/* --- dominant globals (cached-base; byte-proven offsets) ---------------- */

/* *gOv008_InfoPointer -> the ov008 "scene/state" object (int* to a struct).
 * Proven fields (byte offsets): +16 a sub-object, +92 / +104 status flags,
 * +108 a handle. Read via a cached base: `Obj *o = *(Obj**)gOv008_InfoPointer;`*/
extern char gOv008_InfoPointer[];

/* data_ov008_021b2680 / 021b2684 — parallel stride-52 row arrays (a pair; the
 * second is base+4). row[idx] at byte idx*52. */
extern char data_ov008_021b2680[];
extern char data_ov008_021b2684[];

/* Other globals */
extern char gOv008_Shop[];   /* most-referenced (24x) */
extern char gOv008_OpeningPage[];   /* 17x */
extern char data_ov008_021b2b60[];   /* config struct; u16 at +90 (Ov008_DrawListCursor) */
extern char gOv008_PackList[];   /* 13x */
extern char gOv008_CopiesPage[];
extern char data_ov008_021b2670[];

/* --- sinks the reachable cohort leans on (extern, already named) -------- */
/* GraphicsLoad_Run / Task_Invoke — command-record build/commit (cf. ov006).
 * Sound_PlayEffect(id,a1,a2,a3) — status/notify (cf. ov000/ov004).
 * SpriteList_Add / MIi_CpuCopy16 / MIi_CpuClearFast — VRAM helpers.
 * _s32_div_f — signed divide (write `/` or `%`). GraphicsLoad_Init — record alloc.
 * Ov008_CountBits — 32-bit popcount leaf (called by the stride-52 family).
 * Ov008_GetBoughtPack / Ov008_GetBoughtCopy — sibling helpers (call Ov008_GetOrderedCount). */


/* Proven this wave:
 *  - *gOv008_InfoPointer scene object: fields +0(f0), +4(f4), +16(f16 sub-obj), +12(f12
 *    handle/state), +92/+104 status flags, +108 handle. Some callers RE-READ
 *    *gOv008_InfoPointer each access (do NOT cache) — caching adds a callee-saved push.
 *  - 021b2680 / 021b2684 stride-52 row pair; 021b2670 stride-52 rows.
 *  - gOv008_OpeningPage +168 u16 count, +4 u16 mode; 021b2b60 +90 u16 (clamped to 6).
 *  - Ov008_GetOrderedCount(idx) = popcount(data_ov008_021b2680[idx]) + popcount(data_ov008_021b2684[idx]).
 */

/* Families banked (recipes proven this wave):
 *  - GUARDED-CALL / DISPATCH: `o=*gOv008_InfoPointer; if(o->fN) sink(o->fM);` and the
 *    `if(f()!=0 && a0) g(); h();` short-circuit chain (Ov008_DrawCardText,
 *    Ov008_TurnPackTextPage, Ov008_UpdatePackInfo and Ov008_FreeInfo).
 *  - SCAN-LOOP: `for(i;26){k=25-i; if(Ov008_GetOrderedCount(k)){sum-=Ov008_GetOrderedCount(k); if(thr>=sum)return
 *    k;}}` — declare the loop counter BEFORE the accumulator to match reg
 *    numbering (Ov008_GetBoughtPack/Ov008_GetBoughtCopy; the latter returns thr-sum).
 *  - INIT-SEQUENCE: chained `g(f(...), ..)` + a small `for(i;6) init(i+1,tbl)`
 *    (Ov008_StartOpeningScript).
 *  - CLAMP+SCALE+MLA: `v=u16; if(v>N)v=N; r=C/(int)(v<<1); sink(a0*(r<<1)
 *    +r-K, ..)` — v UNSIGNED so the clamp is `movhi` not `movgt` (Ov008_DrawListCursor;
 *    see also Ov008_DrawOpeningCursor).
 *  - RANGE-MAP div-by-const: `if(x<A)0; else if(x>=B)hi; else (x-A)*(k+1)/63` —
 *    HOIST `x-A` above the branches; mwcc regenerates the /63 magic (Ov008_GetTouchedScroll).
 *  - STRIDE-52 ROW-CLEAR: `for(i;26){row->u16 -= Ov008_GetOrderedCount(i); zero fields; row+=52;}`
 *    (Ov008_RemoveBoughtCopies). */




#endif /* OV008_CORE_H */
