/* Promote sketch entries into the VERIFIED block as waves prove them. */
#ifndef OV006_CORE_H
#define OV006_CORE_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

extern char data_ov006_0225c3bc[];   /* (21) */
extern char data_ov006_0225ca3c[];   /* (21) */
extern char data_ov006_0225dd50[];   /* (21) */
extern char data_ov006_0225df48[];   /* (20) */
extern char data_ov006_0224f328[];   /* (19) */
extern char data_ov006_0225de1c[];   /* (13) */
extern char data_ov006_0225dfe0[];   /* (13) */
extern char data_ov006_0225e018[];   /* (13) */
extern char data_ov006_021cf020[];   /* (12) */

/* --- ov006 local sinks --------------------------------------------------
 * Most top local callees are ALREADY MATCHED — `extern` them straight from
 * the tree (no recovery): func_ov006_021c9de8, _021c9dc8, _021c1544,
 * _021ba0f0 (small helpers, x8-10 callers each), _021c6930 (struct
 * accessor: `int f(void *obj){ p=*(void**)(obj+8); if(p) util(p); return 1; }`).
 *
 * The two UNMATCHED top local sinks worth a prototype now [sketch]:        */
extern int func_ov006_021b9ff0(void *self);   /* [sketch] dispatcher on self->f38 (switch); calls main util 020221f8 */
extern int func_ov006_021c688c(void *obj);    /* [sketch] struct accessor: reads obj+0x8/+0xc/+0x14 */

/* --- shared main-arm9 utilities (NOT ov006-local; already in the tree) --
 * The reachable cohort leans heavily on these (NitroSDK / engine helpers) —
 * they are named/matched in main; `extern` from the existing decls, do not
 * redeclare here. Top: func_02001d48 (x18), func_0208dcb4 (x13),
 * func_02094410 (x11), func_02001d78/_02001cec/_02005538/_02006bf0/_02006e00
 * (x9), func_0202165c/_0202160c/_02004f3c (x8).
 */


/* --- callback-dispatch family (5 members) ------------------------------
 * Per-state machine: cb = table[state[0]]; if (cb) { if (cb()) state[1]=0;
 *   return 0; } return 1;   (021b3e88 variant clears state[4] first.)
 * Each member differs ONLY in the (state, table) pair below — clone by swap.
 * gotcha 5: the `return 1` MUST be the fall-through tail, not an early
 * `if (cb==0) return 1;` (that predicates to moveq/popeq).                 */
typedef int (*Ov006StateCb)(void);
extern int          data_ov006_0224f26c[];   /* state[0]=idx,[1]=flag — 021b5514 */
extern Ov006StateCb data_ov006_021cba90[];    /* callback table        — 021b5514 */
extern int          data_ov006_0224f1c8[];   /* state — 021b48b4 */
extern Ov006StateCb data_ov006_021cba54[];    /* table — 021b48b4 */
extern int          data_ov006_0224f210[];   /* state — 021b4e20 */
extern Ov006StateCb data_ov006_021cba6c[];    /* table — 021b4e20 */
extern int          data_ov006_0224f128[];   /* state — 021b391c */
extern Ov006StateCb data_ov006_021cba18[];    /* table — 021b391c */
extern int          data_ov006_0224f170[];   /* state[4]=reset — 021b3e88 variant */
extern Ov006StateCb data_ov006_021cba30[];    /* table — 021b3e88 */

/* --- guarded-call + clear (021b8c6c) -----------------------------------
 * if (g[1]) { sink(g[1]); g[1]=0; } return 1;  (sink is a main-arm9 util)  */
extern int  data_ov006_0224f2c0[];            /* g[1] = a deferred handle */
extern void func_02006e1c(int);               /* main-arm9 sink (also used by 021caf94) */

/* --- singleton globals proven this wave --------------------------------- */
extern char data_ov006_02257428[];            /* u16 fields +0x6c/+0x76 — 021be44c delta-compare */
/* data_ov006_021cf020 (above): the notify-on-truthy status word (021b2a08/2c9c, matched on branch). */

/* The D/E/F families and the dispatch family are the per-state methods of the SAME state machine (they
 * share the 0224f1xx/0224f2xx/0224f3xx structs).
 * =======================================================================
 */

/* --- family D: display-blank "enter" (8 members) -----------------------
 * Clear both engines' DISPCNT display-mode bits, run the per-frame update,
 * then fire the teardown hook iff the per-state struct's +8 word is live:
 *   *(vu32*)0x04000000 &= ~0x1f00; *(vu32*)0x04001000 &= ~0x1f00;
 *   func_02021064(); if (state[2]) func_0200ad74(); return 1;
 * Clone by the per-state struct (same structs as the dispatch family).
 * gotcha: write the SUB register as an inline cast `*(vu32*)0x04001000`,
 * NOT derived from the main pointer, or mwcc swaps the r0/r1 value/address
 * allocation (61% vs 100%).
 * Members: 021b2520 021b30d0 021b36bc 021b3c60 021b44f8 021b4bf8 021b51d0
 *          021b5824  (structs 021cf020 0224f090 0224f0dc 0224f128 0224f170
 *          0224f1c8 0224f210 0224f26c). */
extern void func_02021064(void);              /* per-frame display update */
extern void func_0200ad74(void);              /* teardown hook */
extern int  data_ov006_0224f090[];            /* per-state struct (also 021b2d58 dispatch state) */
extern int  data_ov006_0224f0dc[];            /* per-state struct */

/* --- family E: sub-DISPCNT BGn toggle (8 members) ----------------------
 *   int f(void *this, int on) {
 *     vu32 *r = (vu32*)0x04001000;
 *     if (on) { u32 mode=(*r&0x1f00)>>8, base=*r&~0x1f00;
 *               *r = base | ((mode |  BIT) << 8); }
 *     else    { ...                       (mode & ~BIT) ...        }
 *     return 1; }
 * gotcha: the RMW is DUPLICATED per branch (cmp at top); compute `mode` then
 * `base` as separate temps IN THAT ORDER, or the allocation diverges.
 * Members by BIT: 0x2 → 021c80b4 021ca2f4; 0x4 → 021c8110 021ca350 021cacbc;
 *  0x8 → 021bed5c 021c440c 021c6534.  reg 0x04001000 throughout. */

/* --- family F: per-state "enter"+probe (8 members) ---------------------
 *   int f(void){ int a=021b9ff0(0225c3bc), b=021c1498(0225ca3c);
 *     021c688c(0225dd50); INIT_A();
 *     021ba0f0(0225c3bc); 021c1544(0225ca3c); 021c6930(0225dd50); INIT_B();
 *     int ok = a && b; if (ok) status[0] = VAL; return ok; }
 * gotcha: store `a && b` to a temp so mwcc materialises the branchless
 * cmp/cmpne/movne/moveq bool the orig uses. VAL varies per member (mostly 3).
 * Members (INIT_A, INIT_B, status, VAL):
 *   021b2704 (2668,2690,021cf020,3)   021b2ce0 (2668,2690,021cf020,0xf)
 *   021b32c4 (3218,3240,0224f090,3)   021b38a4 (3804,382c,0224f0dc,3)
 *   021b3e10 (3da8,3dd0,0224f128,3)   021b483c (4640,4668,0224f170,6)
 *   021b4da8 (4d40,4d68,0224f1c8,3)   021b549c (5318,5340,0224f210,6) */
extern int  func_ov006_021c1498(void *);      /* probe B (returns status) */

extern int (*data_ov006_021cb9e8[])(void);     /* dispatch table — 021b2d58 */
extern void func_020057c0(void (*cb)(void));   /* default-handler register */
extern void func_020125e8(void);
extern void func_02007188(int, int, void *);


/* --- "full init" family (7 members, the headline) ----------------------
 * int f(int a): bind 4 VRAM banks via func_02094410, reset engines, configure
 * the 2D engines one of two ways per `a`, blank main DISPCNT mode, switch the
 * sub engine into display mode, prime two render flags, arm frame/HBlank IRQs,
 * then `state[2] = a; return 1`. ~0x220 each; CLONE-BY-ONE-WORD — members differ
 * ONLY in the trailing per-state struct pointer. mwcc reproduces every quirk
 * (mov r2,r0/r1 const-reuse, the `a==0` branchless bool, the 5-arg stack call)
 * with no coaxing. Members↔struct: 021b2300·021cf020 021b2eb0·0224f090
 * 021b349c·0224f0dc 021b3a40·0224f128 021b42d8·0224f170 021b49d8·0224f1c8
 * 021b4fb0·0224f210. (Each member's end = the state's family-D enter start.) */
extern int func_ov006_021b2300(int);          /* full-init seed; clone for the rest */

/* --- "enter" families (call the full-init, then per-subobject setup) ----
 * 0x44 (2): f43d8/f50b0(arg); 2nd-subsystem(dataX, state[3]); 3rd(dataY);
 *           state[0]=4; return 1.   021b45b8·0224f170  021b5290·0224f210.
 * 0x80 (3): f359c/f3b40/f4ad8(1); func_ov006_021b9df8(0225c3bc, K, 0); then 6
 *           fixed per-subobject calls; state[0]=4; return 1. K (mode) varies:
 *           021b377c(0224f0dc,K=2) 021b3d20(0224f128,K=3) 021b4cb8(0224f1c8,K=5). */
extern void func_ov006_021b9df8(void *, int, int);

/* --- "step" family (7 fixed per-subobject updates + enter, 0x70 / short) -
 * func_ov006_021caf94/_021cab24/_021c9de8/_021c7470/_021c6884/_021c1490/_021b9f90
 * over the seven 0225xxxx subobjects, then the state's family-D enter, then
 * `state[0]=1; return 1` (the mov #1 is reused as both the store and the return).
 *  021b3da0(0224f128,enter 021b3c60)  021b4d38(0224f1c8,enter 021b4bf8).
 *  021b592c: the 8th state's trimmed step (one update + enter 021b5824, state
 *  0224f26c). */

/* --- "finalize" family (0x40, 2 members) -------------------------------
 *   f64d0/f6694(data448, state[3]); 4 fixed shutdown calls; state[0]=5; return 1.
 *   021b2e70·0224f090  021b345c·0224f0dc.  (data_ov006_0224f328 is the shared arg.) */
extern char data_ov006_0224f328[];            /* shared "enter"/"finalize" arg ptr */


/* --- "audio init" family (0xa4 plain / 0xc4 channel-gated) --------------
 * Open the per-state sound bank, program the active channel into the mixer
 * stages, set master volume, bind the wave archive (func_0200195c(4, 021cf090,
 * 0x80000)), route the channel, prime the handle, fire func_0203737c(0x24,1,0,-1),
 * then `status[0] = 2; return 1`. The channel is the low 3 bits of word[1] of the
 * global mode object data_02104e6c — read it through an unsigned :3 bitfield so
 * mwcc emits the `lsl #29; lsr #29` extraction (an `& 7` would emit `and`). The
 * -1 arg materialises as `sub r3,r2,#1` (reusing the 0) with no coaxing.
 * 0xa4 (3): 021b2224(bank 021cf054,status 021cf020) 021b3964(0224f134,0224f128)
 *           021b48fc(0224f1d4,0224f1c8).
 * 0xc4 (2): adds `if (chan==0) func_020018b4(0xa0); else func_02001af8(0xa2);`
 *   — write the test as `==0` so the ==0 path is the fall-through the orig uses.
 *   021b2dac(bank 0224f0a0,status 0224f090) 021b3398(0224f0ec,0224f0dc). */
extern struct { int w0; unsigned chan : 3; } data_02104e6c;  /* global mode; chan=word[1]&7 */

/* --- dispatch variants (extend family A, 0x5c, 2 members) ---------------
 * Same  cb = table[state[0]]; if (cb){ if(cb()) state[1]=0; return 0; }  core;
 * no-cb tail does func_02007188(4, 1, data) then returns a per-member constant:
 *   021b21c8: state 021cf020 / table 021cb9a0 / data 021d6de4 — tail returns 1.
 *   021b333c: state 0224f0dc / table 021cba00 / data 021cb438 — tail returns 0. */


/* --- 021b7f5c subobject-setup family (4 members) -----------------------
 * [if (flag)] { func_ov006_021b7f5c(p); func_02012420(arg, p + 292); }
 * func_ov006_021b8c6c(p); return 1;   — clone by guard + the 02012420 arg:
 *   021b6770 unconditional, arg 0;   021b6594 guarded, arg 0;
 *   021b63d0 guarded, arg *(int*)(data_02103fcc + 0xc3c);
 *   021b5cb4 unconditional, Copy32(p+292, data_0210596c, 292) instead of 02012420. */
extern void func_ov006_021b7f5c(void *p);     /* subobject reset (unmatched local) */
extern void func_ov006_021b8d1c(void *p);     /* setup-family pass (021b5cb4) */
/* func_ov006_021b8c6c / func_02012420 already used elsewhere; Copy32/Fill32 = main. */

extern int  func_02006bf0(void *table, int b, int c);  /* alloc handle (main) */
extern void func_0201d428(void *cmd);                   /* fill command record (main) */
extern void func_0201e564(void *cmd);                   /* submit command record (main) */
extern void func_02006e1c(int h);                       /* release handle (main) */

/* data_02104e6c.chan (the unsigned :3 mode field, declared above) is also the
 * mode source for the call orchestrators 021c1574 / 021b555c this wave. */

/* EUR ninja sha1 OK). 15 .c. ======================================================================= */

/* --- command-record family (0201e564) extended ------------------------
 * The dominant ov006 composite: h=02006bf0(table,4,0); 0201d428(cmd);
 * <set cmd[40] fields>; 0201e564(cmd); 02006e00(h). Field +0=h; the +20
 * field RE-READ must be `unsigned short` (ldrh, not ldrsh). Variants:
 *   config-prefixed (021c15cc data_021cdca0 / 021c5bf4 data_021ce04c): a
 *     leading `*(vu16*)0x0400000a=(*r&~3)|3; *(vu16*)..=(*r&0x43)|0xd00`.
 *   conditional clone-3 (021c11f0/13c4/148c): if(entry){0209146c→02006bf0→
 *     record, fields scaled from `slot`} else 02094410 clear. TWO-BUFFER
 *     frame: declare cmd[40] BEFORE buf[32] (mwcc gives the LAST-declared
 *     local the LOWEST sp offset). Members differ in 2 globals + 2 consts
 *     (field base +829/+845, slot +5/+9).
 * Store-scheduling siblings 021ca56c / 021c10bc wall (ship-as-.s). */
extern void OS_SPrintf(void *out, void *a, int b);   /* record descriptor build (main) */
extern int  func_02094410(int a, void *b, int c);        /* region clear (main) */

/* --- guard + switch (jump-table) shape --------------------------------
 * A switch on a dense 0..3 range compiles to `cmp #3; addls pc,pc,sel<<2`
 * ONLY if all four cases are named (else mwcc emits an if-chain) — write
 * `case 2: case 3: default:` even when they collapse to the default.
 * Members: 021b6ae0 (ptr select, no guard), 021b6ba0 / 021b6b30 (guard via
 * func_ov006_021b69d8 then field/-1/0). */
extern int func_ov006_021b69d8(void *base, int sel, int idx, int d); /* region guard */

/* dispatch family gains: 021b2180 (state 021cf020 / table 021cb9a0); 021b3ed8
 * (state 0224f170 / table 021cba30) with a state[4]=1 prologue + no-cb tail
 * `*(02103fcc+60)=state[6]; func_02007188(4,1,021cb438)`. */

/* The two families below are the last cohesive veins; the rest of the tail is reg-alloc/scheduling
 * walls. =======================================================================
 */

/* --- init-sequence family (5: 021b5424/48b8/5490/4818/3290) ------------
 * A per-region kick + 0-2 node registrations, then this invariant 6-sink
 * init over the per-region globals, then a state-word seed:               */
extern void func_ov006_021c1450(void *p);
extern void func_ov006_021c6858(void *p);   /* 021c7470 in some members */
extern void func_ov006_021c7450(void *p);
extern void func_ov006_021c9dc8(void *p);   /* 021c9de8 in some members */
extern void func_ov006_021cab04(void *p);   /* 021cab24 in some members */
extern void func_ov006_021caf24(int *arr);  /* clears 0225e018, lazy-allocs 5 slots */
extern void func_ov006_021b9df8(void *p, int a, int b);   /* node register */

/* --- centred-text-layout family (5: 021c465c/46c0/bf348/6798/4b20) -----
 * q=func_0208dcb4(); 02001cec(buf,pal,3); 02001d48(mode); 02001d78(buf,5);
 * g=func_0202c06c(glyph); func_02004f3c(buf,g,(char*)q+64,
 *   X - func_02005538(g,12,5)/2, 5|12, 12); 02001d78(buf,-1).  Members vary:
 * buf offset, palette, glyph (literal / table[obj[n]] / obj[n]+const), X.   */
extern char *func_0202c06c(int id);           /* text by number (main) */
extern int  func_02005538(char *g, int a, int b);/* measure width (main) */
extern void func_02004f3c(void *buf, char *g, void *base, int x, int e, int f); /* emit (main) */
extern void func_02001cec(void *buf, int pal, int b);
extern void func_02001d78(void *buf, int a);
extern void func_02001d48(int mode);           /* mode = data_02104e6c.chan (:3) */

#endif /* OV006_CORE_H */
