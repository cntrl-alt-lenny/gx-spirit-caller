/* ov012_core.h — shared notes for the overlay-012 clean-C co-drain.
 *
 * ov012 is a map/board overlay (tile lookups, panel transitions, a task spawner).
 * Partially pre-existing (data_ov012_*, two .s funcs, ov012_021ca260) — this is
 * the first reshape-driven wave over the small-function tail.
 *
 * Key globals:
 *   data_ov012_021cc5fc — the main controller block. Referenced MANY times
 *     across calls, so the orig binds it ONCE into a callee-saved reg → bind
 *     `char *d = data_ov012_021cc5fc;` at the top of such funcs. Fields: [0x15c]
 *     mode, [0x160] saved-slot (low nibble), [0x17c] map ptr, [0x180] task,
 *     [0x174..] per-corner offsets.
 *   data_ov012_021cc5c0 — a separate 60-byte variable. The "+0x198" and similar
 *     offsets that the orig adds to it are members of data_ov012_021cc5fc: both
 *     variables are defined in func_ov012_021c9cc0.c, and mwccarm reaches the
 *     second one through the first. Write the member.
 *   data_02103fcc — shared global ([0x3c]/[0x40] pending transition, [0xb6c]
 *     step cursor). Also reloaded per reference.
 *
 * NOTE: like ov009, ov012 has NO real clone families — the one size-histogram
 * pair (0x98: 021cadc8 builder vs 021cbdd4 init) was coincidental. Read seeds
 * before trusting a "clone". And take delink sizes from symbols.txt
 * (`size=0x…`), NOT a disasm line-count (it under/over-counts pool words).
 */
#ifndef OV012_CORE_H
#define OV012_CORE_H

#include "../game/ov012_state.h" /* the layout of data_ov012_021cc5fc */


#endif /* OV012_CORE_H */
