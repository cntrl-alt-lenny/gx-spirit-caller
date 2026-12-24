/* func_020b1958: minimal pass-through thunk to stricmp. */

extern int stricmp(void *p, int);

int func_020b1958(void *p, int arg1) {
    return stricmp(p, arg1);
}
