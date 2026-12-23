/* func_0206e7b0: minimal pass-through thunk to func_0206e0c4; its callers use the result. */

extern int func_0206e0c4(void);

int func_0206e7b0(void) {
    return func_0206e0c4();
}
