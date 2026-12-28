/* Ov002_CountSpellsAndTraps: thunk — `Ov002_CountSpellsAndTrapsWithFilters(arg0, 0, 0, 1)`.
 * Replaces args 1, 2, 3 with constants and tail-calls.
 *
 * mwcc reuses r1 (already 0) for r2 via `mov r2, r1` rather than a
 * second `mov r2, #0` — saves nothing but is the standard emit.
 */

extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);

int Ov002_CountSpellsAndTraps(int a) {
    return Ov002_CountSpellsAndTrapsWithFilters(a, 0, 0, 1);
}
