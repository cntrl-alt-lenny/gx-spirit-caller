/* func_020a05f8: minimal pass-through thunk to func_020a0328. */

extern int func_020a0328(void *p);

int func_020a05f8(void *p) {
    return func_020a0328(p);
}
