/* func_020b1864: minimal pass-through thunk to stricmp. */

extern int stricmp(void *p, int);

int func_020b1864(void *p, int arg1) {
    return stricmp(p, arg1);
}
