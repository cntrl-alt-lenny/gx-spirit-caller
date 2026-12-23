/* func_ov006_021b9cec: arg-shuffling thunk — discards arg0,
 * passes arg1 as r0, sets r1 to global. Returns 1.
 */

extern int OS_SPrintf(int x, void *y);
extern void *data_ov006_021cbe04;

int func_ov006_021b9cec(int unused, int x, int unused2) {
    OS_SPrintf(x, &data_ov006_021cbe04);
    return 1;
}
