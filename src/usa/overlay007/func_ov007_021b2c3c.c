extern void *func_02021174(unsigned int *a0);
extern int func_02021428(int *p);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_020221f8(int idx);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_ov007_021b2bf8(int ctx, int idx1, int idx2);
extern int func_ov007_021b2d00(void *unused0, void *arg1, int arg2);
extern int func_ov007_021b2d84(int *ctx);
extern unsigned int data_020d0e10[];

int func_ov007_021b2c3c(int *ctx) {
    void *slot;
    if (ctx[1] != 0) {
        if (func_ov007_021b2d84(ctx) != 0) {
            func_020371b8(func_ov007_021b2bf8((int)ctx, ctx[4], ctx[5]), -1, 0, 1);
        }
        if (ctx[8] == 3 && ctx[7] != 0) {
            slot = func_02021174(data_020d0e10);
            func_02021428(slot);
            func_ov007_021b2d00(ctx, slot, 0);
        } else if (ctx[8] == 10 && ctx[7] == 0) {
            func_020221e0(0, func_020221f8(0) | 0x4000);
        }
        ctx[8]++;
    } else {
        ctx[8] = 0;
    }
    return 1;
}
