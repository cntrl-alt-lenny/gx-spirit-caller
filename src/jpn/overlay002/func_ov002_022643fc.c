/* func_ov002_022643fc: thunk — tail-call `Ov002_ScanPlayerBackRowEffects(1 - arg, 0x1468)`.
 *
 * 4 insns + 2 pool words = 0x18 bytes. Sibling of the
 * `func_0202b3e8` cluster — same `(size, sig=1)` fingerprint, but
 * the opcode mix differs from the matched main-module thunks: this
 * shape passes a constant in r1 and computes `1 - arg` for r0
 * rather than passing arg through unchanged.
 */

extern int Ov002_ScanPlayerBackRowEffects(int x, int id);

int func_ov002_022643fc(int arg) {
    return Ov002_ScanPlayerBackRowEffects(1 - arg, 0x1468);
}
