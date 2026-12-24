/* func_02063710: minimal pass-through thunk to func_02062918. */

extern int func_02062918(void *p, void *, int);

int func_02063710(void *p, void *arg1, int arg2) {
    return func_02062918(p, arg1, arg2);
}
