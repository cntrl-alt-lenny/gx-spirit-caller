/* THE canonical header — include it from ov002 TUs and trim per file.
 * Future edits go straight to this file.
 *
 * Every type / signature below is PROVEN: compiled into a sample family member under the exact
 * build.ninja ov002 cflags (mwcc 2.0/sp1p5) and byte-compared against the delinked orig .o (bl/pool
 * relocs modulo).
 */
#ifndef OV002_CORE_H
#define OV002_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

/* --- per-player core: 0x868 bytes/player, indexed (player & 1) ---------
 * The dominant Cluster-A globals. Stride between players is 0x868; index
 * a player's region with (player & 1) * 0x868 as a BYTE offset.            */
#ifdef GAME_OV002_DUEL_H_
/* game/ov002_duel.h came first and has declared data_ov002_022cf08c. */
#elif defined(M2C_CONTEXT_BUILD)
struct Ov002022cf16c {
    /* omitted overlapping field at +0x0 */
    char _pad0[2];
    u16 f_2;  /* +0x2, 3 site(s) */
    int f_4;  /* +0x4, 2 site(s) */
    int f_8;  /* +0x8, 1 site(s) */
    int f_c;  /* +0xc, 4 site(s) */
    int f_10;  /* +0x10, 2 site(s) */
    int f_14;  /* +0x14, 2 site(s) */
    char _pad1[4];
    int f_1c;  /* +0x1c, 1 site(s) */
    char _pad2[12];
    int f_2c;  /* +0x2c, 5 site(s) */
    char _pad3[2104];
    int f_868;  /* +0x868, 7 site(s) */
    int f_86c;  /* +0x86c, 2 site(s) */
    int f_870;  /* +0x870, 1 site(s) */
    int f_874;  /* +0x874, 4 site(s) */
    int f_878;  /* +0x878, 1 site(s) */
    int f_87c;  /* +0x87c, 2 site(s) */
    char _pad4[4];
    int f_884;  /* +0x884, 1 site(s) */
    char _pad5[12];
    int f_894;  /* +0x894, 5 site(s) */
};
extern struct Ov002022cf16c data_ov002_022cf08c;
#else
extern char data_ov002_022cf08c[];   /* row table (0x868/player) [member3] */
#endif
extern int  data_ov002_022cf09c[];   /* per-player count table (0x260 list) [member2] */
extern char data_ov002_022cf098[];   /* per-player event count table */
extern int  data_ov002_022cf0a4[];   /* per-player count table (0x3a0 list) [shipped 021ba108] */
#ifdef M2C_CONTEXT_BUILD
struct Ov002022ce950 {
    u16 f_0;  /* +0x0, 73 site(s) */
    u16 f_2;  /* +0x2, 74 site(s) */
    u16 f_4;  /* +0x4, 60 site(s) -- signedness disagreement: [False, True] */
    u16 f_6;  /* +0x6, 40 site(s) */
    char _pad0[2048];
    int f_808;  /* +0x808, 21 site(s) */
    int f_80c;  /* +0x80c, 83 site(s) */
    int f_810;  /* +0x810, 272 site(s) */
    int f_814;  /* +0x814, 10 site(s) */
    int f_818;  /* +0x818, 28 site(s) -- 21/27 loads read the full word unnarrowed, 6/27 narrow to [(13, 0)] */
};
extern struct Ov002022ce950 data_ov002_022ce870;
#else
extern char data_ov002_022ce870[];   /* per-player field table (+0x80c scalar) [member1] */
#endif
/* Typing the extern as the mined struct VALUE (not char[]) in this branch only -- never defined during
 * a real build, see tools/m2c_feed.py's build_context() -- is what actually makes m2c render named
 * fields instead of auto `unkNNN` offsets. Verified: with this branch active, func_ov002_021cb094's
 * m2c --context draft renders `data_ov002_022d008c.f_d2c = 6;` instead of `->unkD2C`.
 */
#ifdef M2C_CONTEXT_BUILD
extern struct Ov002D016c data_ov002_022d008c;
#else
extern char data_ov002_022d008c[];   /* per-player field table (+0xcec scalar) [member1*] */
#endif
extern char data_ov002_022cf0c4[];   /* per-player field table */
#ifdef M2C_CONTEXT_BUILD
extern struct Ov002Ce288 data_ov002_022ce1a8;
#else
extern char data_ov002_022ce1a8[];   /* per-player field table */
#endif
#ifdef M2C_CONTEXT_BUILD
struct Ov002022cd3f4 {
    int f_0;  /* +0x0, 128 site(s) */
    int f_4;  /* +0x4, 91 site(s) */
    int f_8;  /* +0x8, 78 site(s) */
    int f_c;  /* +0xc, 4 site(s) */
    int f_10;  /* +0x10, 4 site(s) */
    int f_14;  /* +0x14, 9 site(s) */
    int f_18;  /* +0x18, 16 site(s) */
    int f_1c;  /* +0x1c, 259 site(s) */
    int f_20;  /* +0x20, 171 site(s) */
    int f_24;  /* +0x24, 16 site(s) */
    int f_28;  /* +0x28, 5 site(s) */
    int f_2c;  /* +0x2c, 1 site(s) */
    int f_30;  /* +0x30, 1 site(s) */
    int f_34;  /* +0x34, 1 site(s) */
    int f_38;  /* +0x38, 3 site(s) */
    int f_3c;  /* +0x3c, 2 site(s) */
    int f_40;  /* +0x40, 1 site(s) */
    int f_44;  /* +0x44, 1 site(s) */
    int f_48;  /* +0x48, 1 site(s) */
    int f_4c;  /* +0x4c, 1 site(s) */
    char _pad0[8];
    int f_58;  /* +0x58, 5 site(s) */
    int f_5c;  /* +0x5c, 1 site(s) */
    int f_60;  /* +0x60, 1 site(s) */
    char _pad1[8];
    int f_6c;  /* +0x6c, 1 site(s) */
    int f_70;  /* +0x70, 2 site(s) */
    int f_74;  /* +0x74, 1 site(s) */
    char _pad2[24];
    int f_90;  /* +0x90, 4 site(s) */
    char _pad3[8];
    int f_9c;  /* +0x9c, 31 site(s) */
    int f_a0;  /* +0xa0, 5 site(s) */
    int f_a4;  /* +0xa4, 5 site(s) */
    int f_a8;  /* +0xa8, 14 site(s) */
    int f_ac;  /* +0xac, 2 site(s) */
    int f_b0;  /* +0xb0, 3 site(s) */
    char _pad4[8];
    int f_bc;  /* +0xbc, 1 site(s) */
    char _pad5[4];
    int f_c4;  /* +0xc4, 6 site(s) */
    char _pad6[6];
    u16 f_ce;  /* +0xce, 3 site(s) */
    char _pad7[8];
    int f_d8;  /* +0xd8, 6 site(s) */
    char _pad8[16];
    int f_ec;  /* +0xec, 2 site(s) */
    int f_f0;  /* +0xf0, 2 site(s) */
};
extern struct Ov002022cd3f4 data_ov002_022cd314;
#else
extern char data_ov002_022cd314[];   /* per-player field table */
#endif
/* 20-byte (0x14) sub-row array starts at (row + 0x30); slot.id is a 13-bit
 * field read lsl#19;lsr#19 — type it as a BITFIELD, never (v<<19)>>19
 * (mwcc folds that to & 0x1fff; gotcha 6/16).  [member3]                   */
struct Ov002Slot { unsigned int id : 13; };

/* Accessor "self" pointer: a u16 at +2 carries a bit0 "player" flag, read
 * as a 1-bit field (lsl#31;lsr#31 — bitfield, not & 1).  [member5]         */
struct Ov002Self { u16 f0; u16 b0 : 1; };


/* 0x868 sub-row accessors — pass (self, player, idx) straight through.     */
extern int  func_ov002_021c1e10(struct Ov002Self *self, int player, int idx); /* [member2] */
extern int  func_ov002_021c1d64(struct Ov002Self *self, int player, int idx); /* [member1] */

/* command sink: r0 = command id, r1..r3 = (often packed) payload.          */
extern int  func_ov002_0229acd0(int cmd, int a, int b, int c);   /* [member1] */

/* list sink: (player, kind=13, 0) is the dominant call shape.              */
extern int  func_ov002_02253370(int a, int b, int c);            /* [member2] */

/* arg-pack sink: r0 is a packed u16 built by the caller.                   */
extern int  func_ov002_021d46ac(int packed, int a, int b, int c);/* [member2] */

/* --- sinks already matched on main (signatures are ground-truth) -------- */
extern int  func_ov002_021bc1a8(int player, int idx);            /* [shipped 021bcf04] slot-ready */
extern int  func_ov002_021ff2cc(struct Ov002Self *self);         /* [shipped .s] bool query */
extern int  func_ov002_021ca1d8(int a);/* [shipped] thunk → 021c9ff4(a,0) */
extern void func_ov002_021b90e4(int *dst, const int *src);       /* [shipped] *dst = *src */

/* The band largely reuses the <0x100 vocabulary above; these are the extra top sinks + globals it
 * needs. Band members are COMPOSITE (multi-sink orchestrators, not pure wrappers), so the header gives
 * shared types/sigs — the bodies are still per-function hand-RE. Sigs marked [shipped …] are ground-
 * truth from a matched .c on main; [member 021ea0c4] are verified here by byte-compile.
 */

/* per-something flag/state tables the band's tickers + hub key off. */
extern int  data_ov002_022cd664[];   /* flag table, indexed by a small id [shipped 021ae320] */
extern u16  data_ov002_022ce640[];   /* node fallback ring (mod 128) [shipped 0223dda4] */

/* d008c / ce1a8 are per-player FIELD tables (declared char[] above).
 *
 * The `char[]` externs above are UNTOUCHED — 20 already-matched TUs
 * here `#include "ov002_core.h"` and cast-offset into `data_ov002_022d008c`
 * / `data_ov002_022ce1a8` directly; re-typing either extern to a struct
 * would conflict with that char[] declaration the moment BOTH are in
 * scope in the same TU (verified: a same-symbol, different-type
 * redeclaration is a hard C constraint violation, not shadowing — a
 * standard-C syntax check on exactly this pattern confirms it errors).
 * The ~5 existing files that already want struct-style access instead
 * don't include core.h at all today, for the same reason.
 *
 * So the structs below are reached through a cast-pointer macro, not a
 * redeclared extern — semantically identical to what every existing
 * `*(TYPE *)(data_ov002_022d008c + N)` site already does by hand, just
 * through one shared, comprehensively-mined layout instead of
 * re-deriving a partial view (or a from-scratch `struct g016c { ... }`)
 * per file:
 *     D016C->rand_state             // was *(int*)(data_ov002_022d008c+0xce4)
 *     CE288->f_5a8                  // was *(int*)(data_ov002_022ce1a8+0x5a8)
 * Two offsets in each struct (marked below) had a MINORITY of access
 * sites narrow the field with a lsl/lsr shift pair while the majority
 * read it as a plain word; the emitted type follows the majority
 * (matches every already-shipped reference checked), but the minority
 * sites are worth a second look.
 */

struct Ov002D016c {
    char _pad0[2];
    u16 f_2;
    char _pad1[24];
    int f_1c;
    int f_20;
    char _pad2[172];
    int f_d0;
    int f_d4;
    int f_d8;
    int f_dc;
    int f_e0;
    char _pad3[3072];
    int rand_state;   /* +0xce4: func_ov002_021affbc's proven MSVC LCG state */
    int f_ce8;         
    int f_cec;
    int f_cf0;
    int f_cf4;
    int f_cf8;
    int f_cfc;
    int f_d00;
    int f_d04;
    int f_d08;
    int f_d0c;
    void *f_d10;
    int f_d14;
    int f_d18;
    int f_d1c;
    int f_d20;
    int f_d24;
    int f_d28;
    int f_d2c;
    int f_d30;
    int f_d34;
    int f_d38;
    int f_d3c;
    int f_d40;
    int f_d44;         
    int f_d48;
    int f_d4c;
    int f_d50;
    int f_d54;
    int f_d58;
    int f_d5c;
    int f_d60;
    int f_d64;
    int f_d68;
    int f_d6c;
    int f_d70;
    int f_d74;
    int f_d78;
    int f_d7c;
    int f_d80;
    int f_d84;
    int f_d88;
    int f_d8c;
    int f_d90;
    int f_d94;
    int f_d98;
    int f_d9c;
};
#define D016C ((struct Ov002D016c *)data_ov002_022d008c)

/* Mined the same way, 45 observed offsets across 1945 access sites.
 * +0x69c has the same majority-vote-vs-minority-narrowed shape as
 * d008c's two flagged offsets above (23/24 unnarrowed, 1/24 narrows to
 * u16) -- kept `int`. */
struct Ov002Ce288 {
    char _pad0[2];
    u16 f_2;
    u16 f_4;
    u16 f_6;
    char _pad1[2];
    u16 f_a;
    u16 f_c;
    char _pad2[1138];
    int f_480;
    int f_484;
    int f_488;
    int f_48c;
    int f_490;
    int f_494;
    char _pad3[256];
    int f_598;
    int f_59c;
    int f_5a0;
    int f_5a4;
    int f_5a8;
    int f_5ac;
    int f_5b0;
    int f_5b4;
    int f_5b8;
    int f_5bc;
    int f_5c0;
    int f_5c4;
    int f_5c8;
    int f_5cc;
    int f_5d0;
    int f_5d4;
    int f_5d8;
    u8 f_5dc;
    char _pad4[31];
    int f_5fc;
    char _pad5[124];
    int f_67c;
    int f_680;
    int f_684;
    int f_688;
    int f_68c;
    char _pad6[4];
    int f_694;
    int f_698;
    int f_69c;         
    int f_6a0;
    int f_6a4;
    int f_6a8;
    int f_6ac;
    int f_6b0;
    int f_6b4;
    int f_6b8;
};
#define CE288 ((struct Ov002Ce288 *)data_ov002_022ce1a8)

/* hub: gate on a flag table, then post a command (84 band callers). */
extern void func_ov002_021ae320(int a, int b);                   /* [shipped] cd664[a]?ret:0229acd0(0x31,0,b,0) */

/* d008c-state boolean query (no args). */
extern int  func_ov002_0225930c(void);                           /* [shipped] */

/* d008c-field → 021d46ac arg-pack wrapper. */
extern int  func_ov002_021e277c(int arg0);                       /* [shipped] → 021d46ac(packed,...) */

/* game-state tickers (no args) — read ce1a8/d008c, may post via 021b1490. */
extern void func_ov002_021e2b6c(void);                           /* [shipped] */
extern void func_ov002_021e2a4c(void);                           /* [shipped] */

/* node / VBits accessor: arr8[idx] for idx<5 else ce640 ring. */
extern u16  func_ov002_0223dda4(void *node, int idx);            /* [shipped] */

/* event-send sink (id, arg, out-ptr, kind). */
extern void func_ov002_021b1490(int a, int b, u16 *out, int kind);/* [shipped via 021e2b6c] */

/* accessor guard + sink used by band-sized 0x868 accessors (pass-through). */
extern int  func_ov002_021b8eec(int player, int idx);            /* [member 021ea0c4] accessor guard */
extern int  func_ov002_021c1fa4(struct Ov002Self *self, int player, int idx, int d); /* [member 021ea0c4] */

/* THE LEVER (re-confirmed, dominant): an ov002 forwarder keeps its incoming args
 * LIVE by passing them THROUGH to the sink, which bumps the scratch reg the body
 * uses. Diagnose from the orig: a base/temp in r2 (not r1) => 1 pass-through arg
 * (r1 live); a temp in r3 => 2 pass-through args (r1,r2 live). Match by declaring
 * the sink with that arity and forwarding (021b4124/422c/022037c0 = +arg1;
 * 021f0e68 = +arg1,arg2; 021f1f78 = +arg1,arg2). A forwarder that keeps r0 across
 * the call RETURNS the sink's result (021f0e68 — 0x183e store goes to r1, not r0).
 *
 * Other recipes confirmed this wave:
 *  - tail-call: `return sink(...)` with no frame -> `ldr ip,=sink; ...; bx ip`
 *    (021ae5a0/0226b184/022952b4/0220cf80).
 *  - value-map `v = arg ? 1 : 0` must be the `if` form (`v=0; if(arg)v=1;`) to get
 *    `mov#0;movne#1`, NOT the ternary (`movne#1;moveq#0`) (021ff05c).
 *  - bitfields: bit0 via `struct{u16 b0:1;}` (lsl#31;lsr#31, NOT &1); a multi-field
 *    holder `struct{u16 b0:1; u16 f1:5;}` reads once + extracts both (0220cf80).
 *  - ASYMMETRIC shift extract is safe as raw C `(unsigned)(x<<17)>>23` (mwcc does
 *    NOT fold unequal shifts; only symmetric `(x<<N)>>N` folds to a mask) (02208578).
 */

/* Recipes added:
 *  - PASS-THROUGH to a core.h-declared sink whose prototype is too-few-args: call
 *    via a fn-ptr cast `((R(*)(T*,int))func)(self, arg1)` — emits a clean DIRECT
 *    `bl` and sets up the extra live arg (021b0623c... i.e. 0220614c).
 *  - 021d46ac ARG-PACK FAMILY: `func_021d46ac((u16)((arg0?0x8000:0)|KIND),
 *    (u16)arg1, tag, 0)` tail-call. Members 021d864c/8770 (kind 41), 021df618
 *    (43, tag1), 021e269c (81).
 *  - flag-compare-vs-bitfield: `if (*(int*)(d008c+3308) == self->b0)` folds the
 *    bitfield `>>31` into the cmp (`cmp ip,r2,lsr#31`); inline return-0 matches
 *    when it's the FIRST/only such return (02206010/34); branches when a later
 *    return-0 is shared (02216440 — defer).
 *
 * LEGACY (dual-compile) FINDING: these are mwcc-2.0 functions (orig epilogues are
 * `pop {r3,pc}` / `bx lr`). The .legacy.c (1.2/sp2p3) compile produces a DIFFERENT
 * frame (`stmfd {lr}; sub sp,#4; bx lr`) — it does NOT match. So the predication-
 * vs-branch near-miss here is a 2.0-internal codegen choice, NOT legacy; dual-
 * compile does not rescue them. (Contrast: main's stragglers ARE legacy.)
 *   021b90f0 (the held swap): its `stmfd {r3}; sub sp,#4; …; bx lr` frame matches
 *   NEITHER 2.0 NOR sp2p3 NOR sp3 (sp3 epilogue is `pop {pc}`) — a genuine
 *   straggler (-O0 or hand-asm), candidate for .s escape.
 *
 * Picks: 0220b0ec 0220614c 0228a778 0228a864 0229e704 022aeb08 0220dd38 0220cc50
 *   02215ad4 021d864c 021d8680 021df618 021e269c 02206010 02206044 02207f14 021dec64.
 * CLASSIFICATION refinement: matchable-C bucket (census ~1738) is real, but its
 * EASY sub-tier is the forwarders/predicates; the arithmetic/inline-branch bodies
 * are matchable-in-principle-but-codegen-finicky — slower hand-RE, partial wall.
 * =======================================================================
 */

/* The "select the fast sub-tier" strategy held: 16 of ~22 attempted (the misses are the codegen-
 * finicky sub-tier, deferred as planned).
 *
 * NEW — INDIRECT-DISPATCH FAMILY (022574ac/c54/ca8): resolve a record, then
 * tail-`blx` a handler stored in it:
 *   char *r = func_0225737c(arg0);
 *   int (*fn)(void*,int);
 *   if (r == 0 || (fn = *(int (**)(void*,int))(r + OFF)) == 0) return 1;
 *   return fn(arg0, arg1);                       // OFF = 12 / 16 / 20
 * mwcc emits `blx r2`. (dcheck gotcha: objdump renders `blx reg` as
 * `msr SP_hyp, reg, LSR pc` — the LSR form, distinct from `bx`'s LSL form;
 * teach the comparator both, else a true match shows as a 1-line near-miss.)
 *
 * Recipes reused / extended:
 *  - 021d46ac ARG-PACK family now has 3-payload members: 021d86b4
 *    `(pack(41), (u16)arg1, (u16)arg2, 0)`; 021e19fc `(pack(51), 13, (u16)arg2,
 *    (u16)arg1)`.
 *  - per-player 0x868 stride + Ov002Slot.id (32-bit holder, lsl#19;lsr#19):
 *    0228dc98 `base = cf08c + (arg0&1)*0x868; ((Ov002Slot*)(base+arg1*20+48))->id`.
 *  - pass-through arg1 (02237870/02233f6c — the d008c value lands in r2 => r1
 *    live); a `>> 1` bit-test needs an UNSIGNED holder (else `asr` not `lsr`).
 *  - load-ORDER steers reg-alloc: declare the operand the orig loads FIRST first
 *    (0220cde8: `int b=…+2152; int a=…+0;` to match `ldr r2,[+2152]` first).
 *  - a forwarder that RETURNS 0 after its last call (not the call's result) —
 *    `f(...); return 0;` — orig has a trailing `mov r0,#0` (0222b614).
 *
 * Picks: 0220b650 0226da8c 022858a4 02286868 0220cde8 02237870 02233f6c 022574ac
 *   02257b6c 02257bc0 0228dc98 021d86b4 021e19fc 02202228 0226ac34 0222b614.
 * =======================================================================
 */

/* HARDER tier this wave (0x3c-0x44): the easy forwarder/predicate shapes thin and the codegen-finicky
 * class grows, so yield landed at the target floor (14).
 *
 * NEW / refined recipes:
 *  - the PASS-THROUGH LEVER also rescues "mirror-reg" near-misses: when the holder
 *    lands in r2 (not r1) on a PURE-looking predicate, the sink takes a live arg
 *    — forward it (02291f10: func_02291050(arg0, arg1) -> holder to r2, matches).
 *  - u16-HOLDER slot id: `struct { u16 id : 13; }` for an ldrh-loaded id (distinct
 *    from core.h's 32-bit Ov002Slot); asymmetric index `(unsigned)(x<<23)>>21`
 *    (0220a85c/aa20, kind-8 guard + d0170 table + tail-call).
 *  - DUAL-BITFIELD holder `struct { u16 b0:1; u16 :11; u16 f12:2; }` reads the u16
 *    once and extracts bit0 + a high field (02291f10/0220afa4).
 *  - value-map `r = 0; if (v <= N) r = 1; return r;` (pre-zeroed) emits `movls`
 *    WITHOUT the `movhi` that `return v <= N` adds (02208f14).
 *  - multi-counter OR predicate `a>0 || b>0 || c>0` -> cmp/cmple chain (022b37cc).
 *
 * Picks: 021de4a8 02208fc8 0220a058 02281884 0220435c 02242488 021debec 0220afa4
 *   022b37cc 021d1afc 0220a85c 0220a930 02208f14 02291f10.
 * =======================================================================
 */

/* The LAST pure-easy select wave: the ≤0x38 vein is now exhausted (27 uncarved ≤0x38 remain, ~half
 * catalogued finicky-defers).
 *
 * Picks: 021f80b4 0223b340 0221283c 0228dcf4 022476b8 022b9240 021f8508 02288104
 *   02271988 0229d044 0226b000 0226b13c.
 * =======================================================================
 */

/* Converted 27 catalogued backlog funcs; the breakdown sizes the real matchable-vs-walled split.
 *
 * NEW levers:
 *  - the (u8) byte-pack lever recovers the func_021d46ac ARG-PACK FAMILY
 *    (125 callers, the 021d5xxx cluster): full arg-pack tail-calls
 *    (guard + bit0/`>>1` derivations + `(u8)lo|((u8)hi<<8)` payload + stacked
 *    u16 args). 021d5c18/5c50/5be0/5a6c/5ca4/5a08. A DRAIN vein, not a wall.
 *  - `if (r == 0) return r;` (the guard value, already in r0) elides the
 *    `moveq` that `return 0` adds (021d5b60/5be0/5ca4).
 *  - INLINE-vs-BRANCH: a `goto shared_label` (or `switch` for a value chain)
 *    makes mwcc BRANCH the early `return CONST` to a shared epilogue — but
 *    ONLY when >=2 returns share it (02267ea8 goto, 021efc48 switch,
 *    0220d6d0 goto). A SINGLE early-return predicates regardless (021f9508,
 *    0220c1d0); frameless predicates too (02201d48, 02205cd8). And even when
 *    the structure matches, a reg-mirror residue can remain -> .s.
 *
 * The byte-pack + scheduling classes are real C.
 *
 * .c picks: 021d5c18 021d5b60 021d5af0 021d597c 021d5bb4 021d5918.
 * .s picks: 02267ea8 021efc48 0220d6d0 022058ac 021f9508 0220c1d0 02201d48
 *   02205cd8 0220ce1c 022abe4c 0220cf08 02273a2c 022575f0 0223b2dc 021b90f0
 *   021b9ac0 021d59c4.
 *
 * Same root cause as every other reversal in that sweep.
 */

/* VEIN RECALIBRATION: the byte-pack class is far thinner than 358's "~30-50" (that was the whole arg-
 * pack family).
 *
 * NEW template: 0223a78c = MEDIUM GUARD-CHAIN BYTE-PACK — N guards that
 * branch to a shared `return 0` (goto end lever, 358) + arg-pack with (u8)
 * byte-pack payloads. Scales to the 13 large builders if a future pass wants
 * them. 021d8324 = 7-arg (u8) byte-pack.
 *
 * GOTCHAS: mwcc is C89 (declare before statements; mid-block `int v=...` is a
 * syntax error). A core.h-declared guard sink must be used at its declared
 * arity/type (func_021c1d64(self,a,b); func_0223dda4 returns u16).
 *
 * .c picks: 021d8324 0223a78c.
 */

#endif /* OV002_CORE_H */
