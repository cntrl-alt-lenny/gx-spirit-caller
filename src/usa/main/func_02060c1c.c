/* func_02060c1c: minimal pass-through thunk to Gs_IsSocketReadable. */

extern int Gs_IsSocketReadable(void *p);

int func_02060c1c(void *p) {
    return Gs_IsSocketReadable(p);
}
