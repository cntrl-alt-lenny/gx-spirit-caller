/* func_ov002_02264528: thunk — tail-call `Ov002_ScanPlayerMonsterEffects(1 - arg, 0x1487)`.
 * Same shape as func_ov002_022644e4; different target + id.
 */

extern int Ov002_ScanPlayerMonsterEffects(int x, int id);

int func_ov002_02264528(int arg) {
    return Ov002_ScanPlayerMonsterEffects(1 - arg, 0x1487);
}
