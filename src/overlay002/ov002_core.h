/* ov002_core.h — canonical ov002 per-player core types + shared-sink
 * signatures for the Cluster-A batch drain (brief 286; band extension
 * brief 296; consolidated to this single build copy in brief 298).
 *
 * THE canonical header — include it from ov002 TUs and trim per file.
 * Future edits go straight to this file.
 *
 * Every type / signature below is PROVEN: compiled into a sample family
 * member under the exact build.ninja ov002 cflags (mwcc 2.0/sp1p5) and
 * byte-compared against the delinked orig .o (bl/pool relocs modulo).
 * Provenance per entry: [memberN] = N sample members byte-verified
 * (briefs 286/296); [shipped] = already a matched .c/.s on main.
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
/* game/ov002_duel.h came first and has declared data_ov002_022cf16c. */
#elif defined(M2C_CONTEXT_BUILD)
/* Mined by tools/build_struct_bank.py from 17 observed offsets across 51 access sites (brief 613). */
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
extern struct Ov002022cf16c data_ov002_022cf16c;
#else
extern char data_ov002_022cf16c[];   /* row table (0x868/player) [member3] */
#endif
extern int  data_ov002_022cf17c[];   /* per-player count table (0x260 list) [member2] */
extern char data_ov002_022cf178[];   /* per-player event count table */
extern int  data_ov002_022cf184[];   /* per-player count used by Ov002_AddToExtraDeck */
#ifdef M2C_CONTEXT_BUILD
/* Mined by tools/build_struct_bank.py from 9 observed offsets across 661 access sites (brief 613). */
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
extern struct Ov002022ce950 data_ov002_022ce950;
#else
extern char data_ov002_022ce950[];   /* per-player field table (+0x80c scalar) [member1] */
#endif
/* M2C_CONTEXT_BUILD (brief 609): m2c's --context type inference keys off
 * a symbol's DECLARED type, not any macro that aliases it -- the D016C /
 * CE288 cast-pointer macros below are pure preprocessor text and m2c's
 * parser never sees them. Typing the extern as the mined struct VALUE
 * (not char[]) in this branch only -- never defined during a real build,
 * see tools/m2c_feed.py's build_context() -- is what actually makes m2c
 * render named fields instead of auto `unkNNN` offsets. Verified: with
 * this branch active, func_ov002_021cb174's m2c --context draft renders
 * `data_ov002_022d016c.f_d2c = 6;` instead of `->unkD2C`. */
#ifdef M2C_CONTEXT_BUILD
extern struct Ov002D016c data_ov002_022d016c;
#else
extern char data_ov002_022d016c[];   /* per-player field table (+0xcec scalar) [member1*] */
#endif
extern char data_ov002_022cf1a4[];   /* per-player field table */
#ifdef M2C_CONTEXT_BUILD
extern struct Ov002Ce288 data_ov002_022ce288;
#else
extern char data_ov002_022ce288[];   /* per-player field table */
#endif
#ifdef M2C_CONTEXT_BUILD
/* Mined by tools/build_struct_bank.py from 39 observed offsets across 888 access sites (brief 613). */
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
extern struct Ov002022cd3f4 gOv002_Battle;
#else
extern char gOv002_Battle[];   /* per-player field table */
#endif
/* 20-byte (0x14) sub-row array starts at (row + 0x30); slot.id is a 13-bit
 * field read lsl#19;lsr#19 — type it as a BITFIELD, never (v<<19)>>19
 * (mwcc folds that to & 0x1fff; gotcha 6/16).  [member3]                   */
struct Ov002Slot { unsigned int id : 13; };

/* Accessor "self" pointer: a u16 at +2 carries a bit0 "player" flag, read
 * as a 1-bit field (lsl#31;lsr#31 — bitfield, not & 1).  [member5]         */
struct Ov002Self { u16 f0; u16 b0 : 1; };

/* --- shared-sink signatures --------------------------------------------
 * The batch lever (brief 282): forward the incoming args THROUGH to the
 * sink so they stay live in r0/r1/r2 (reserving those regs); a sink call
 * is what anchors register colouring across the family (gotcha 9/15/26).  */

/* 0x868 sub-row accessors — pass (self, player, idx) straight through.     */
extern int  func_ov002_021c1ef0(struct Ov002Self *self, int player, int idx); /* [member2] */
extern int  func_ov002_021c1e44(struct Ov002Self *self, int player, int idx); /* [member1] */

/* command sink: r0 = command id, r1..r3 = (often packed) payload.          */
extern int  func_ov002_0229ade0(int cmd, int a, int b, int c);   /* [member1] */

/* list sink: (player, kind=13, 0) is the dominant call shape.              */
extern void Ov002_AddToCardList(int a, int b, int c);            /* [member2] */

/* Ov002_QueueCommand stores the command and its three arguments as four halfwords. */
extern void Ov002_QueueCommand(u16 packed, u16 a, u16 b, u16 c);

/* --- sinks already matched on main (signatures are ground-truth) -------- */
extern int  Ov002_IsZoneUsable(int player, int idx);            /* slot-ready */
extern int  func_ov002_021ff3bc(struct Ov002Self *self, int unused1);    /* bool query */
extern int  Ov002_CanSpecialSummon(int a); /* calls Ov002_CanSpecialSummonExceptSource */
extern void Ov002_CopyCardWord(int *dst, const int *src);       /* [shipped] *dst = *src */

/* =======================================================================
 * 0x100-0x200 BAND extension (brief 296)
 *
 * The band largely reuses the <0x100 vocabulary above; these are the extra
 * top sinks + globals it needs. Band members are COMPOSITE (multi-sink
 * orchestrators, not pure wrappers), so the header gives shared types/sigs
 * — the bodies are still per-function hand-RE. Sigs marked [shipped …] are
 * ground-truth from a matched .c on main; [member 021ea1b4] are verified
 * here by byte-compile. See brief-296.
 * ======================================================================= */

/* per-something flag/state tables the band's tickers + hub key off. */
extern int  data_ov002_022cd744[];   /* flag table, indexed by a small id [shipped 021ae400] */
extern u16  data_ov002_022ce720[];   /* fallback ring for Ov002_GetTargetSlot */

/* d016c / ce288 are per-player FIELD tables (declared char[] above).
 * Brief 609 mined the full field layout below from every access site
 * across the delinked build (tools/build_struct_bank.py), not just the
 * handful this comment used to name by hand (f3300/f3308/f3340/f_d50/
 * f_d64; ce288.f1484/.f1488/.f1492/.f1496/.f1672 — all still present
 * below, now with real offsets/widths for every OTHER field too).
 *
 * The `char[]` externs above are UNTOUCHED — 20 already-matched TUs
 * here `#include "ov002_core.h"` and cast-offset into `data_ov002_022d016c`
 * / `data_ov002_022ce288` directly; re-typing either extern to a struct
 * would conflict with that char[] declaration the moment BOTH are in
 * scope in the same TU (verified: a same-symbol, different-type
 * redeclaration is a hard C constraint violation, not shadowing — a
 * standard-C syntax check on exactly this pattern confirms it errors).
 * The ~5 existing files that already want struct-style access instead
 * don't include core.h at all today, for the same reason.
 *
 * So the structs below are reached through a cast-pointer macro, not a
 * redeclared extern — semantically identical to what every existing
 * `*(TYPE *)(data_ov002_022d016c + N)` site already does by hand, just
 * through one shared, comprehensively-mined layout instead of
 * re-deriving a partial view (or a from-scratch `struct g016c { ... }`)
 * per file:
 *     D016C->rand_state             // was *(int*)(data_ov002_022d016c+0xce4)
 *     CE288->f_5a8                  // was *(int*)(data_ov002_022ce288+0x5a8)
 * Two offsets in each struct (marked below) had a MINORITY of access
 * sites narrow the field with a lsl/lsr shift pair while the majority
 * read it as a plain word; the emitted type follows the majority
 * (matches every already-shipped reference checked), but the minority
 * sites are worth a second look. */

/* Mined by tools/build_struct_bank.py from 55 observed offsets across
 * 2077 access sites (brief 609). +0xce4 is func_ov002_021b009c's proven
 * MSVC LCG rand_state (u32); +0xce8/+0xd44 are the majority-vote-vs-
 * minority-narrowed disagreements above (1/5 and 1/142 sites narrow to
 * a 16-bit read respectively — both kept `int` to match the ~60
 * shipped references, which are all unnarrowed). */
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
    int rand_state;   /* +0xce4: func_ov002_021b009c's proven MSVC LCG state */
    int f_ce8;         /* +0xce8: 4/5 sites unnarrowed, 1/5 narrows to u16 -- see brief-609 doc */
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
    int f_d44;         /* +0xd44: 141/142 sites unnarrowed, 1/142 narrows to u16 -- see brief-609 doc */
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
#define D016C ((struct Ov002D016c *)data_ov002_022d016c)

/* Mined the same way, 45 observed offsets across 1945 access sites.
 * +0x69c has the same majority-vote-vs-minority-narrowed shape as
 * d016c's two flagged offsets above (23/24 unnarrowed, 1/24 narrows to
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
    int f_69c;         /* +0x69c: 23/24 sites unnarrowed, 1/24 narrows to u16 -- see brief-609 doc */
    int f_6a0;
    int f_6a4;
    int f_6a8;
    int f_6ac;
    int f_6b0;
    int f_6b4;
    int f_6b8;
};
#define CE288 ((struct Ov002Ce288 *)data_ov002_022ce288)

/* hub: gate on a flag table, then post a command (84 band callers). */
extern void func_ov002_021ae400(int a, int b);                   /* [shipped] cd744[a]?ret:0229ade0(0x31,0,b,0) */

/* d016c-state boolean query (no args). */
extern int  Ov002_IsTargetPicked(void);                           /* [shipped] */

/* d016c-field → Ov002_QueueCommand arg-pack wrapper. */
extern void Ov002_QueueDeckShuffle(int arg0);

/* game-state tickers (no args) — read ce288/d016c, may post via 021b1570. */
extern void func_ov002_021e2c5c(void);                       /* [shipped] */
extern void func_ov002_021e2b3c(void);                       /* [shipped] */

/* node / VBits accessor: arr8[idx] for idx<5 else ce720 ring. */
struct node;
extern u16  Ov002_GetTargetSlot(struct node *node, int idx);            /* [shipped] */

/* event-send sink (id, arg, out-ptr, kind). */
extern void func_ov002_021b1570(int a, int b, u16 *out, int kind);/* [shipped via 021e2c5c] */

/* accessor guard + sink used by band-sized 0x868 accessors (pass-through). */
extern int  Ov002_IsTrapMonster(int player, int idx);            /* [member 021ea1b4] accessor guard */
extern int  func_ov002_021c2084(struct Ov002Self *self, int player, int idx, int d); /* [member 021ea1b4] */

/* Compiler notes for overlay 2.
 * THE LEVER (re-confirmed, dominant): an ov002 forwarder keeps its incoming args
 * LIVE by passing them THROUGH to the sink, which bumps the scratch reg the body
 * uses. Diagnose from the orig: a base/temp in r2 (not r1) => 1 pass-through arg
 * (r1 live); a temp in r3 => 2 pass-through args (r1,r2 live). Match by declaring
 * the sink with that arity and forwarding (021b4204/Ov002_CanActivateEmbodimentOfApophis = +arg1;
 * Ov002_FitsSlotSerialSpell = +arg1,arg2; Ov002_FitsSlotBubbleShuffle = +arg1,arg2). A forwarder
 * that keeps r0 across
 * the call RETURNS the sink's result (Ov002_FitsSlotSerialSpell — 0x183e store goes to r1, not r0).
 *
 * Examples:
 *  - tail-call: `return sink(...)` with no frame -> `ldr ip,=sink; ...; bx ip`
 *    (021ae680/0226b274/Ov002_AiUsesJadeInsectWhistle/0220d070).
 *  - value-map `v = arg ? 1 : 0` must be the `if` form (`v=0; if(arg)v=1;`) to get
 *    `mov#0;movne#1`, NOT the ternary (`movne#1;moveq#0`) (021ff14c).
 *  - bitfields: bit0 via `struct{u16 b0:1;}` (lsl#31;lsr#31, NOT &1); a multi-field
 *    holder `struct{u16 b0:1; u16 f1:5;}` reads once + extracts both (0220d070).
 *  - ASYMMETRIC shift extract is safe as raw C `(unsigned)(x<<17)>>23` (mwcc does
 *    NOT fold unequal shifts; only symmetric `(x<<N)>>N` folds to a mask)
 *    (Ov002_CanActivateKingOfTheSwamp).
 *
 * Recipes added:
 *  - Ov002_QueueCommand ARG-PACK FAMILY: `Ov002_QueueCommand((u16)((arg0?0x8000:0)|KIND),
 *    (u16)arg1, tag, 0)` tail-call. Members 021d873c (kind 41), Ov002_QueueSendCardId
 *    (43, tag1), Ov002_QueueShowHandCard (81).
 *  - flag-compare-vs-bitfield: `if (*(int*)(d016c+3308) == self->b0)` folds the
 *    bitfield `>>31` into the cmp (`cmp ip,r2,lsr#31`); inline return-0 matches
 *    when it's the FIRST/only such return (Ov002_CanActivateThunderOfRuler); branches when a later
 *    return-0 is shared (02216530).
 *
 * INDIRECT-DISPATCH FAMILY (02257594/c54/ca8): resolve a record, then
 * tail-`blx` a handler stored in it:
 *   char *r = func_02257464(arg0);
 *   int (*fn)(void*,int);
 *   if (r == 0 || (fn = *(int (**)(void*,int))(r + OFF)) == 0) return 1;
 *   return fn(arg0, arg1);                       // OFF = 12 / 16 / 20
 * mwcc emits `blx r2`. (dcheck gotcha: objdump renders `blx reg` as
 * `msr SP_hyp, reg, LSR pc` — the LSR form, distinct from `bx`'s LSL form;
 * teach the comparator both, else a true match shows as a 1-line near-miss.)
 *
 * Recipes reused / extended:
 *  - Ov002_QueueCommand ARG-PACK family now has 3-payload members: Ov002_QueueShowTargetCopy
 *    `(pack(41), (u16)arg1, (u16)arg2, 0)`; Ov002_QueueRemoveFromPlayByDeckCopy `(pack(51), 13,
 *    (u16)arg2, (u16)arg1)`.
 *  - per-player 0x868 stride + Ov002Slot.id (32-bit holder, lsl#19;lsr#19):
 *    0228dda8 `base = cf16c + (arg0&1)*0x868; ((Ov002Slot*)(base+arg1*20+48))->id`.
 *  - pass-through arg1 (Ov002_ResolveMacroCosmos/0223405c — the d016c value lands in r2 => r1
 *    live); a `>> 1` bit-test needs an UNSIGNED holder (else `asr` not `lsr`).
 *  - load-ORDER steers reg-alloc: declare the operand the orig loads FIRST first
 *    (Ov002_CanActivateLifeEqualizer: `int b=…+2152; int a=…+0;` to match `ldr r2,[+2152]` first).
 *  - a forwarder that RETURNS 0 after its last call (not the call's result) —
 *    `f(...); return 0;` — orig has a trailing `mov r0,#0` (Ov002_ResolveDarkMirrorForce).
 *
 * NEW / refined recipes:
 *  - the PASS-THROUGH LEVER also rescues "mirror-reg" near-misses: when the holder
 *    lands in r2 (not r1) on a PURE-looking predicate, the sink takes a live arg
 *    — forward it (Ov002_AiUsesMassDriver: func_02291160(arg0, arg1) -> holder to r2, matches).
 *  - u16-HOLDER slot id: `struct { u16 id : 13; }` for an ldrh-loaded id (distinct
 *    from core.h's 32-bit Ov002Slot); asymmetric index `(unsigned)(x<<23)>>21`
 *    (Ov002_CanActivateMispolymerization, kind-8 guard + d0250 table + tail-call).
 *  - DUAL-BITFIELD holder `struct { u16 b0:1; u16 :11; u16 f12:2; }` reads the u16
 *    once and extracts bit0 + a high field (Ov002_AiUsesMassDriver/Ov002_CanActivateDesCroaking).
 *  - value-map `r = 0; if (v <= N) r = 1; return r;` (pre-zeroed) emits `movls`
 *    WITHOUT the `movhi` that `return v <= N` adds (Ov002_CanActivateMindWipe).
 *  - multi-counter OR predicate `a>0 || b>0 || c>0` -> cmp/cmple chain (022b3910).
 *
 *  - DISPATCH-ORDER INVERSION: a 2-way `if (k > N) special(); else default()` where
 *    the orig BRANCHES the >N case (default inline) → write `if (k <= N) return
 *    default(); return special();` so mwcc emits `bhi special`. The C condition's
 *    polarity picks which arm inlines (021f81a4, 0223b430 — both first came out
 *    `bls`/`ble` inverted).
 *  - THE `(u8)` BYTE-PACK LEVER: `(u8)lo | ((u8)hi << 8)` compiles to
 *    `and; and; orr …,lsl#8` (matches orig), whereas `(lo&0xff)|((hi&0xff)<<8)`
 *    triggers mwcc's `lsl#24; …lsr#16` peephole. The `(u8)` cast is the steer
 *    (0226b0f0/22c).
 *  - HALFWORD SINK PARAMS ARE `u16`, NOT `short`: a sink that `strh`-stores its args
 *    must declare them u16, else CALLERS truncate with `asr` (sign-extend) where the
 *    orig uses `lsr` (see the callers of 0226acf8).
 *  - ternary `arg1 ? 2 : arg0` (else = an incoming arg already in r0) → `cmp r1,#0;
 *    movne r0,#2` (no moveq) (02271a78).
 *  - counter loop `for (i<N) if (a[i]) a[i+K]++` matches byte-exact (no strength-
 *    reduction) (0229d154); but a loop that RETURNS `base+i*8` DOES get an induction
 *    variable (0223b3cc).
 *
 *  - Wrappers of Ov002_QueueCommand pack each pair of bytes using u8 casts
 *    (guard + bit0/`>>1` derivations + `(u8)lo|((u8)hi<<8)` payload + stacked
 *    u16 args).
 *  - Returning the guard value already in r0 can avoid a second move.
 *  - INLINE-vs-BRANCH: a `goto shared_label` (or `switch` for a value chain)
 *    makes mwcc BRANCH the early `return CONST` to a shared epilogue — but
 *    ONLY when >=2 returns share it (02267f90 goto, 021efd38 switch,
 *    Ov002_CanActivateHuntingInstinct goto). A SINGLE early-return predicates regardless (021f95f8,
 *    Ov002_CanActivatePhotonGeneratorUnit); frameless predicates too
 *    (Ov002_CanActivateForcedRequisition, 02205dc8). And even when
 *    the structure matches, the register allocation can differ.
 * Use the declared parameter and result types (func_ov002_021c1e44(self,a,b); Ov002_GetTargetSlot
 * returns u16).
 */

#endif /* OV002_CORE_H */
