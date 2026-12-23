/* func_02073d80(arg): r = 0; if (func_02073df0()) {
 *   inv = ~data_0219ee08; if ((inv & arg) == inv) r = 1; } return r. */

extern int data_0219ee08;
extern int func_02073df0(void);

int func_02073d80(int arg) {
    int r = 0;
    if (func_02073df0() != 0) {
        int inv = ~data_0219ee08;
        if ((inv & arg) == inv)
            r = 1;
    }
    return r;
}
