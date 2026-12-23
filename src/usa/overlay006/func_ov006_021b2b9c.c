/* func_ov006_021b2b9c: cf020-guard. gotcha 1 return r. */
extern int func_ov005_021acea8(void);
extern int data_ov006_021cf020;
int func_ov006_021b2b9c(void) {
    int r = func_ov005_021acea8();
    if (r) data_ov006_021cf020 = 12;
    return r;
}
