/* func_020b1958: minimal pass-through thunk to stricmp. */

extern void stricmp(void *p);

void func_020b1958(void *p, int unused1) {
    stricmp(p);
}
