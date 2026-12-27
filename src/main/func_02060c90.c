/* func_02060c90: minimal pass-through thunk to Gs_IsSocketReadable. */

extern int Gs_IsSocketReadable(void *p);

int func_02060c90(void *p) {
    return Gs_IsSocketReadable(p);
}
