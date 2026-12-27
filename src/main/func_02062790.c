/* func_02062790: minimal pass-through thunk to func_02062320. */

extern int func_02062320(void *p, void *src);

int func_02062790(void *p, void *arg1) {
    return func_02062320(p, arg1);
}
