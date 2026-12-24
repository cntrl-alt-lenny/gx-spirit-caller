/* func_02062790: minimal pass-through thunk to func_02062320. */

extern int func_02062320(void *p, int);

int func_02062790(void *p, int arg1) {
    return func_02062320(p, arg1);
}
