/* Pack_GetPercent: byte read of stride-0x1c table indexed by `arg - 1`.
 *
 * mwcc folds the subtract-by-1 ahead of the multiply; the indexed
 * load uses register-form addressing (no immediate offset).
 */

extern unsigned char data_021063f0[];

unsigned char Pack_GetPercent(int idx) {
    return data_021063f0[(idx - 1) * 0x1c];
}
