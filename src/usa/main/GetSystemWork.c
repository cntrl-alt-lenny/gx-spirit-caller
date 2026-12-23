/* GetSystemWork (was func_02018af4): rename-cascade pilot.
 *
 * Returns the address of the arm9 main system state singleton at
 * `data_02104e78` — a 0x92c-byte BSS structure accessed by 189
 * callers across main for system-level state (flags, mode bits,
 * subsystem handles, per-frame counters). The satellites shipped
 * in earlier waves (#136, #145) decomp its offset-specific
 * getter/setter/bitfield wrappers; this match closes out the root
 * accessor itself.
 *
 * 2 ARM instructions + 1 literal-pool word, 0xc bytes.
 *
 * Naming: "SystemWork" follows Nintendo-era convention (Work = state
 * struct) and matches the role — a BSS singleton accessed by "get
 * pointer, read/write offset" code. The specific structure layout
 * isn't yet analyzed beyond what the offset-getter satellites
 * touched (roughly 0x800..0x920 contains flag/mode state), so the
 * name stays at the module-level granularity.
 *
 * Cascade signal: `find_cascades.py` predicts 23 callers promote from hard → medium on this rename
 * (plus the tier-promotions that come from prior waves' satellite matches merging into the placeholder
 * → named chain).
 *
 * Future briefs can extend the rename to the struct + its fields.
 */

extern char data_02104e78[];

char *GetSystemWork(void) {
    return data_02104e78;
}
