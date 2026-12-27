/* func_0205d504: run func_0205d560(a0, func_0205d534, &out{a1,0}, 0) with
 * func_0205d534 as the per-item callback; return out[1]. legacy_sp3 tier (1.2/sp4). */
extern int func_0205d534(int a0, int *a1, int *a2);
extern int func_0205d560(int pp, void *fn, int *);
int func_0205d504(int a0, int a1){
    int local[2];
    local[0] = a1;
    local[1] = 0;
    func_0205d560(a0, (void *)func_0205d534, local);
    return local[1];
}
