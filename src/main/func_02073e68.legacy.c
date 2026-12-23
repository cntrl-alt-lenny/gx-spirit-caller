/* func_02073e68(arg): r = 0; if (func_02073ed8()) {
 *   inv = ~data_0219eee8; if ((inv & arg) == inv) r = 1; } return r. */

extern int data_0219eee8;
extern int func_02073ed8(void);

int func_02073e68(int arg) {
    int r = 0;
    if (func_02073ed8() != 0) {
        int inv = ~data_0219eee8;
        if ((inv & arg) == inv)
            r = 1;
    }
    return r;
}
