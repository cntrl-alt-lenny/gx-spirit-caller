# Factory 1216 night: reviews (EUR)

Two reviews cover this batch. The early Verifier review of the first 121
functions is kept below, with its lists set as tables. Its fixes are in
`1a458d9ac` (see [`factory-1216-night.md`](factory-1216-night.md)). The last
section reviews the 10 functions integrated after it.

## Early review: `2eb3d5525..71c17d064`

Reviewed blind at `71c17d064`, in a detached Verifier worktree. No build,
configure, ninja or gate3 was run. Bytes were not re-checked.

### Verdict: FIX FIRST (no blockers)

Nothing I found makes the ROM, the ledger or the baselines wrong:

- Every call and data reference in the 121 new `.c` files names the same symbols as the `.s` it replaced. The two exceptions are improvements (finding 8).
- Every cross-overlay reference goes to an overlay that loads alongside the caller.
- The ledger and delinks are clean.

Four should-fix items are in this batch's own files. They are the same classes that factory-1215 fixed before merge: new files that contradict each other, and casts or raw offsets used to steer the compiler. They are cheap to fix or to justify. If Brain defers them, record them as follow-ups. The notes need no action in this batch.

### Findings

| # | File:line | What is wrong | Exact suggested fix | Severity |
|---|---|---|---|---|
| 1 | `src/overlay016/func_ov016_021b6688.c:25-26,67`; `func_ov016_021b700c.c:21`; `func_ov016_021b7230.c:22,50-58` | Three new ov016 files declare the same two callees three different ways (details below). The casts exist only to fit a wrong prototype. The comment at `021b700c.c:18-20` says the declared type changes load order, so the type is being used to steer codegen. | (a) In `021b6688.c`, declare `extern void func_ov016_021b7230(void *arg);` and call `func_ov016_021b7230(p);`. (b) Pick one prototype for `func_ov016_021b7504` and use it in all three new files. `021b6688.c` and `021b700c.c` both pass `data_ov016_021baca4`/`data_ov016_021bac8c` as addresses, so `(int, void *, int, void *, void *)` is the natural one. If `021b7230.c` then stops matching, keep its int locals and add a one-line comment saying so, as `021b700c.c` does. Re-run fastmatch on the three files. | should-fix |
| 2 | `src/overlay010/func_ov010_021b72c0.c:22,129,134`; `src/overlay020/func_ov020_021aaeac.c:14,34,37` | `extern int Task_PostLocked(void *, int, int);` and then `Task_PostLocked((void *)total,4,0)`: a byte size is cast to `void *` and a buffer comes back as `int`. Three other new files in this batch use `void *Task_PostLocked(int size, int align, int flags)`: `func_ov000_021b074c.c:39`, `func_ov000_021b44dc.c:22` and `func_ov000_021b53a0.c:5`. `021b53a0.c:4` even says "This caller passes a byte size and uses the returned buffer". | Use `extern void *Task_PostLocked(int size, int align, int flags);` in both files. Drop the `(void *)` casts on the size. Store the result as `void *`, or `char *` at `021aaeac.c:34`. In `021b72c0.c:129,134`, store it with `*(void **)(d+0x344)=...`. | should-fix |
| 3 | `src/overlay009/func_ov009_021ab9f8.c:15-16,81` | `extern void func_ov009_021ad214(int unused, u16 *dst, const u16 *src, int count, ...);` is a variadic declaration of a non-variadic 4-parameter definition (`src/overlay009/func_ov009_021ad214.c`), used to push a fifth argument (`0x00600100`, stored to `[sp]` before the `bl` in the original). Calling a non-variadic function through a variadic prototype is undefined behaviour in C. | Declare the real fifth argument: `extern void func_ov009_021ad214(int unused, u16 *dst, const u16 *src, int count, int palette);`. That definition file is outside this batch's range, so leave it to Brain to add the unused fifth parameter there. | should-fix |
| 4 | `src/overlay004/func_ov004_021d1b08.c:49,99,95,106`; `src/overlay022/func_ov022_021aadf0.c:78`; `src/overlay006/func_ov006_021b6898.c:39-40` vs `:58`; `src/overlay003/func_ov003_021cd7dc.c:12,21,23` (and 5 more loops) | Struct members are rebuilt from raw offsets, next to code using the same member by name (details below). These are second views of the same object, used to defeat CSE or steer address arithmetic. They are not neighbouring symbols. | Try the plain form: `count=&state->counts[side];`, `selected=&state->selected[side];`, `int *duration=&state->durations[index];`, `entry=(Entry *)(self+0x62a0);`, and a `Player *p=s->players; ... p++` walk. Where fastmatch then fails, keep the raw form with a one-line comment naming the member it stands for. | should-fix |
| 5 | Old definitions called by new files | New callers use the results of seven sets of old functions defined `void` (list below). Each callee forwards a callee's or callback's `r0`, so the new callers are right and the old definitions are wrong. | Outside this batch's range: Brain follow-up to give those definitions their real return types. | note |
| 6 | New definitions vs old callers | Several new definitions are correct by their `.s`, but older callers now contradict them (list below). | Outside range: Brain follow-up to fix the old callers' prototypes. | note |
| 7 | New callers passing extra arguments | New callers pass arguments that old definitions omit. Each file has an honest comment. | Same class as factory-1215 #4 ("argument counts now agree"). Brain follow-up: add the unused parameter to each definition. | note |
| 8 | `src/main/func_02060520.legacy_sp3.c:3`; `src/overlay004/func_ov004_021d1b08.c:9,140-141` | The `.s` had `data_020bece4+0x78`, `data_ov004_02200e00+0x24` and `+0xc`. The C names the real targets: `data_020bed5c`, `data_ov004_02200e24` and `data_ov004_02200e0c`, all present in `symbols.txt` at exactly those addresses. This is why the 3 `wrong-target` baseline lines were dropped. | None: these are improvements. | note |
| 9 | `src/main/func_02060520.legacy_sp3.c:9-11`; `src/overlay017/func_ov017_021b2ddc.c:25-28`; `src/overlay000/func_ov000_021adfc4.c:9-12`; `src/main/func_020a3190.legacy.c:17-20`; `src/overlay002/func_ov002_0228d544.c:10-12`; `src/overlay006/func_ov006_021b6898.c:3-4` | A local prototype retypes an old definition's `int` as a pointer, or uses `()` to avoid narrowing, "needed for the match". Every case carries a comment. | Leave as is. Brain follow-up: retype the old definitions so the comments can go. | note |
| 10 | Fitted shapes | Fitted shapes, of the kind the 1215 review recorded as notes (list below). The `goto`s in the four libc/SDK-style files follow the shape of the real library source. | None. | note |
| 11 | `src/main/func_02098478.legacy.c:18-22` | Five empty-parens externs with no comment: `func_02098618`, `func_02098620`, `func_02098628`, `func_020986b8`, `func_020986c0`. Their addresses are only taken, never called, and passed as `void (*)()` callbacks, so they are harmless. | Optional: declare them with their real prototypes (`int f(void)` or `int f(int,int)` and so on). | note |
| 12 | `src/overlay002/func_ov002_0229ade0.c:24` vs `src/overlay002/func_ov002_021b947c.c` (both new) | `extern unsigned int func_ov002_021b947c(u16);` but the new definition is `u32 func_ov002_021b947c(u32 key)`. The callers already cast `(u16)packed`, so the `u16` parameter adds nothing. | Declare `(u32)`. | note |
| 13 | `src/overlay010/func_ov010_021b72c0.c:13-15,92` | `extern const Rect data_ov010_021b8908;`, then `(&data_ov010_021b8908)[1]`. The definition is `const unsigned short data_ov010_021b8908[16]` (32 bytes, 4 rectangles), so the read stays inside the object, but the extern type contradicts the definition. The comment says an array declaration does not match. | Optional: `extern const Rect data_ov010_021b8908[4];` and `data_ov010_021b8908[1]`, if it matches. | note |
| 14 | `src/overlay004/func_ov004_021d1b08.c:123-124` | `(void *)3` is passed as the `void *p` parameter of `func_ov004_021ca0a4`. The old definition probably mistypes that parameter. | Brain follow-up on `func_ov004_021ca0a4.c`. | note |

Details for some rows:

| Finding | Detail |
|---|---|
| 1 | `func_ov016_021b7504` is declared `(int, void *, int, void *, void *)` in `021b6688.c`, `()` in `021b700c.c` and `(int, void *, int, int, int)` in `021b7230.c`. The last one goes with `canvas=(int)data_ov016_021baca4;` and `j=(int)(base+0x44)` … `(void *)j`. |
| 1 | `021b6688.c:25` declares `extern int func_ov016_021b7230(int *p);` and calls it with `(int *)p` (an `Input *`). Its new definition, in the same batch, is `void func_ov016_021b7230(Input *arg)`. The return value is not used. |
| 4 | `count=(int *)((char *)state + ((u32)side << 2) + 0x3c0c);` is `&state->counts[side]`. By the declared `State`, `counts` is at 0xa4+0x3b68 = 0x3c0c. |
| 4 | `selected=...+0x3c64` is `&state->selected[side]`. |
| 4 | `cards=(int *)state` … `((State *)cards)->cards[0][*selected]` walks one side's cards through a punned `State *`. |
| 4 | `int *duration=(int *)((char *)state + (unsigned)index*4 + 0x10b8);` is `&state->durations[index]`; `durations` is at 0x10b8, and line 79 uses `state->durations[(unsigned)index]` directly. |
| 4 | `entry = (Entry *)(self + 0x2a0); entry = (Entry *)((char *)entry + 0x6000);` while line 58 writes `self + 0x62a0`. |
| 4 | `Bank *p = (Bank *)s; ... p=(Bank *)((char *)p+0x6c)` views `State.players[side]` (`sizeof(Player)`=0x6c, `cursor` at 0xd4). |
| 5 | `func_0201afdc.c:52` uses `func_020139c4()`. Its definition is a two-call forwarder that returns `func_02013998`'s `r0`. |
| 5 | `func_02051b10.legacy_sp3.c:34` uses `func_020454cc` (a callback thunk). |
| 5 | `func_0204e9b8.legacy_sp3.c:39` uses `func_02068d98`. |
| 5 | `func_ov002_02280df4.c:76` uses `func_ov002_021b30ac`. |
| 5 | `func_ov002_021dcc48.c:62,89,169` use `func_ov002_021c229c`. |
| 5 | `func_ov020_021ac71c.c:274-375` sums `func_ov020_021ab8f8`, `_021ab964`, `_021ab9d0`, `_021aba54`, `_021abac0`, `_021abb2c` and `_021abb94`. |
| 6 | `func_ov002_021b947c(u32 key)` reads `r0` (`cmp r0, r5`), but 7 old callers declare `(void)`: `func_ov002_021b9b64.c:3`, `func_ov002_0220e650.c:17`, `_02216424`, `_02220e54`, `_02229a88`, `_02241fec`, `_022648c8`. |
| 6 | `func_ov000_021ad660(unsigned)` reads `r0` (`mov r4, r0`); the old `ov000_021acebc.c` declares `(void)`. |
| 6 | `func_020a41f8(u16 *)` reads `r0`; the old `func_020a36dc.legacy.c` declares `(void)`. |
| 6 | `func_02080d38` takes 6 parameters and reads `[sp,#0x74]`; the old `func_02080728.c` declares `(void)`. |
| 6 | `func_0207fda4` is `void` and leaves `r0` undefined, yet the old `func_0207fce8/fd08/fd28/fd48.c` write `return func_0207fda4(p)` as `int`. |
| 6 | `func_ov002_021e06e4` takes 3 parameters and never reads `r3`; the old `func_ov002_021e104c.c` passes 4. |
| 6 | `func_ov002_0229ade0(int command, Args args)` (a by-value 12-byte struct, the `r0-r3` spill shape) is declared with 4 ints or `(int, ...)` by about 80 old callers. The ABI is equivalent. |
| 7 | `func_ov013_021ca7cc.c:40` passes `char *out` to `func_0201aaa0(int x)`, a dispatcher that forwards `r1`. |
| 7 | `func_ov004_021cc7bc.c:11`, `func_ov004_021dabcc.c:19` and `func_ov006_021c3c78.c:11` pass an id to `func_0202b9ec(void)`, which forwards `r0` to `func_0202b0b4`. |
| 7 | `func_0201afdc.c:24` passes `id` to `func_0201a110(void)`. |
| 7 | `func_ov015_021b5818.c` passes 3 arguments to `func_ov015_021b405c` (2 parameters). |
| 7 | `func_ov005_021ae5a4.c:35`, `func_ov017_021b5130.c:21`, `func_ov002_0229ade0.c:40`, `func_ov006_021b6898.c:11` and `func_ov017_021b2ddc.c:30` pass `self` to `(void)` callees. `func_ov006_021b8bf4` and `func_ov017_021b34c4` are new here, and their `.s` overwrite `r0` before reading it, so `(void)` is right. |
| 7 | `func_ov002_02200084.c`, `_0221e650.c`, `_02228890.c` and `_0227ddf8.c` pass 2 arguments to 1-parameter callees. |
| 10 | `func_0201afdc.c:78` `if (rare) { } else continue;` and `:81` `if (!func_0201a110(id)) { } else continue;` are empty `if`s. |
| 10 | `func_0207fda4.legacy_sp3.c:41-42` uses `switch (resource->extra != 0) { case 0: return; }`, a `switch` on a comparison. |
| 10 | `func_020048c0.c:21-23` has `goto drawGlyph` inside a macro (commented). |
| 10 | `func_02003f70.c:174`, `func_02094a20.legacy.c:26`, `func_020b0558.c:69`, `func_020b0cbc.c:68`, `func_0209c364.legacy.c:60,96` and `func_02090c44.legacy.c` (OS_VSNPrintf-style `put_hex`/`put_invalid`) use `goto`. |

### Mechanical checks run (real output)

| # | Check | Result |
|---|---|---|
| 1 | Diff shape, `git diff --name-status 2eb3d5525..71c17d064` | 121 A, 121 D and 22 M (20 EUR `delinks.txt`, `docs/ledger/attempts.tsv`, `tools/reference_baseline.txt`). Nothing under `config/usa`, `config/jpn`, `src/usa` or `src/jpn`. Tiers: 103 `.c`, 7 `.legacy.c`, 11 `.legacy_sp3.c`. |
| 2 | Relocation targets, C vs replaced `.s` (every `bl`/`b` target, `.word` and `.extern` in the `.s` against every identifier in the `.c` that is in `config/eur/**/symbols.txt`) | Equal sets for all 121, apart from register names caught from `bx rN`, the local typedef `Entry`, and finding 8 (`func_02060520`, `func_ov004_021d1b08`). No `.s` used a raw `.word` call that the C turned into a name. |
| 3 | Overlay residency | ov004, ov012 and ov013 call ov000; ov010, ov016 and ov017 call ov005. Each caller overlay starts after the callee overlay ends (ov000 0x021aa4a0-0x021c9d58 vs 0x021c9d60; ov005 0x021aa4a0-0x021b224c vs 0x021b2280), as in every other file there (ov012: 222 refs to ov000, 0 to ov002). |
| 4 | Same-address aliases | One: `data_02104f1c` (alias `data_02104f1c_alias`), the canonical name, as in the `.s`. |
| 5 | Prototype script (EUR) | 34 empty-parens externs; all but the six in finding 11 under a justifying comment. Conflicts in findings 1, 2, 5, 6, 7 and 12. Other differences are type spelling only (`Copy32`, `OS_SPrintf` `char`/`signed char`, `func_0202c0c0` `int`/`char *`, `Vram_GetBankBaseCD` `int`/`void *`). |
| 6 | Banned constructs | `volatile` only on 0x04xxxxxx MMIO. No `asm`, `__asm`, `#pragma` or raw data tables. Hard-coded non-MMIO addresses (0x027fffa8, 0x027ffe40, 0x027ffc40, 0x05/0x06xxxxxx, 0x07000400) were raw literals in the `.s` too. Constant arithmetic only the `(x&1)*0x868+off` row idiom and screen coordinates. `goto` in 7 files (finding 10). |
| 7 | `python tools/check_fake_matches.py` | `raw-data-directive 0, section-override 0, data-in-pragma-section 0, text-unit-without-function 0, register-pin 0, do-while-zero 3, volatile-local 1 (baseline entries 4)`, `check_fake_matches: OK`, exit 0. |
| 8 | `python tools/validate_attempts.py` | At `71c17d064`: 20603 rows, 0 errors, `shipped-with-C-lever` 31, `shape_conflicts` 66, exit 0. Base ledger: 19757 rows, the same counts. Nothing new. |
| 9 | Ledger rows (script) | The first 19758 lines equal the base file. 846 rows appended (121 `shipped`, 725 `parked`); one `shipped` row per new `.c` and none without a file; tier equals suffix, `match_pct` 100, `text_size` equals `symbols.txt`; none shipped before; no `parked` row in the same tier as its `shipped` row. |
| 10 | Tier honesty | All 7 `.legacy.c` originals have the two-step `ldmia {...,lr}; bx lr` epilogue; all 11 `.legacy_sp3.c` push an odd register set without r3 and return with `ldmia {...,pc}`. One default `.c`, `func_ov002_0229ade0`, has a two-step epilogue: the 2.0 argument-spill shape, consistent with its by-value `Args`. |
| 11 | Delinks | 121 `-src/...s:` and 121 `+src/...c:` header lines, no other change. `check_delink_dupes: OK (81 delinks.txt, no duplicate .text addresses)`, exit 0. |
| 12 | Baselines | `reference_baseline.txt` loses exactly 3 lines (`func_02060520.s` +0xd8, `func_ov004_021d1b08.s` +0x9fc and +0xa00, finding 8), adds none. No remaining line in either baseline names a changed file. |

### Not done / could not verify

| Item | Detail |
|---|---|
| No build | No fastmatch, objdiff, ninja, gate3, `check_match_invariants.py` or pytest, so the suggested fixes for findings 1-4 were not tested here; each says what to do if one does not match. |
| Bytes | ROM SHA-1 not re-checked (out of scope). |
| USA and JPN | Not looked at; no USA/JPN files changed. |
| Reading coverage | About 15 of 121 files read in full or large part (`func_ov004_021d1b08`, `func_ov010_021b72c0`, `func_ov002_0229ade0`, `func_ov016_021b7230`, `func_ov006_021b6898`, `func_020048c0`, `func_0201afdc`, `func_0207fda4`, `func_02060520`, `func_020056a4`, `func_02098478`, parts of `func_ov022_021aadf0` and `func_ov003_021cd7dc`); the rest by scripts and greps. |
| Regex limits | Prototype and cast scans use regexes, not a C parser; unusual or multi-line declarations may be missed, and artefacts were discarded by hand. |
| Old definitions | Findings 5-7 show only that the old definitions contradict the caller's bytes, not that each is wrong in every respect. |

## Later delta review: `1a458d9ac..fa8125b41`

The Worker reviewed the 10 later functions with the same checks, and tested
each change: built in a worktree with the 10 functions flipped to C,
`fastmatch.py eur` 100% and the factory reference check `OK` before and after.
A deliberately wrong constant first showed 99.9% `DIFF`. Verdict: **PASS**
after `dcce4388c`.

| Check | Result |
|---|---|
| Functions | `func_0200a7a4`, `func_02012cc8`, `func_0201ce94`, `func_020278dc`, `func_020810dc` (`legacy_sp3`), `func_ov002_022470c4`, `func_ov002_022561e0`, `func_ov002_02276bb8`, `func_ov002_02297d68`, `func_ov006_021bd8ac` |
| References | Same symbol sets as each replaced `.s` (only extra name: local typedef `Entry`); callees in main or the caller's own overlay |
| Delinks | 10 `-src/...s:` and 10 `+src/...c:` header lines, nothing else |
| Ledger | Old ledger a byte-exact prefix; 171 rows (10 `shipped`, 161 `parked`); one `shipped` row per file with its tier, 100 and the `symbols.txt` size; no earlier `shipped` row; no same-tier `parked` row |
| Tier | `func_020810dc` pushes nine registers without `r3` and returns with `ldmia {...,pc}`; the other nine build with the default compiler |
| Banned constructs | No `volatile` outside MMIO, no `asm`, `#pragma`, `goto` or non-MMIO address |

| File | Fixed in `dcce4388c` |
|---|---|
| `func_ov002_02276bb8.c` | `func_ov002_021b947c` declared `u32 (u32 key)`, as defined (was `u16 (int)`); punned `((Selection *)self)->player`/`->slot` now `self->sel.player`/`.slot`. Still 100%. |
| `func_0200a7a4.c` | `*(int *)((char *)out + word * 4)` is `out[word]`, which gives 65.7%; raw form kept with a comment. |
| `func_ov002_022470c4.c` | Raw views of a `data_ov002_022cf16c` row (`cards[type+slot].card`; `hand[i].id` and `count` in the loop); member forms give 15.6% and 77.1%; kept with comments. |

| Note (follow-up) | Detail |
|---|---|
| `func_0201ce94.c` | Declares `int func_02020b78()` (commented: forwards `r0`-`r2` to a three-argument callee); old definition `void func_02020b78(void *p)` |
| `func_ov002_022470c4.c` | Declares `int func_ov002_021c84e0()` and passes two arguments; old definition is a thunk `(int a, int b, int _unused, int d)` that forwards `r3` |
| `func_ov002_02297d68.c` | Uses `func_ov002_021afbc4()` as a count; old definition returns `void *`. Four old callers declare its own parameter `void *` or `int`; it takes `int player`. `func_ov002_02257ab8(struct Node *, int)` vs old `(int a, int b)` |
| `func_ov002_022561e0.c` | Casts `func_ov002_02256150` to the callback type of `func_ov002_021b42e4` |
| Type spelling only | `func_02092748` (`char *`/`OSMutex *`), `func_0201d47c` (`Sub *`/`Obj *`), `func_0200a7a4` (`int *`/`u32 *`) |
