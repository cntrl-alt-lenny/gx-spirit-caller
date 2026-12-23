/* func_020a0504: minimal pass-through thunk to func_020a0234. */

extern int func_020a0234(void *p);

int func_020a0504(void *p) {
    return func_020a0234(p);
}
