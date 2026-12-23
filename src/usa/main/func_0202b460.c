/* func_0202b460: equality check against two card IDs (0x18f6, 0x19bc).
 *
 * 7 insns + 1 pool = 0x20 bytes.
 *
 * mwcc derives the 2nd constant via `addne #0xc6` (0x19bc - 0x18f6),
 * saving a pool word vs loading both constants. Sibling of
 * func_0202b480 (0x18f9 vs 0x18f9+0xad=0x19a6).
 */

int func_0202b460(int id) {
    return id == 0x18f6 || id == 0x18f6 + 0xc6;
}
