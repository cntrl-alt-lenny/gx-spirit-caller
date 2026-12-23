extern void func_020060f4(int *out_a, int *out_b);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_020371b8(int a0, int a1, int a2, int a3);
extern int func_ov006_021cad9c(char *self);

int func_ov006_021cab2c(char *self) {
    int x, y;
    int dx, dy, sx, sy;
    if (*(int *)(self + 8) == 0) return 1;
    if (func_02006160()) {
        func_020371b8(0x84, -1, 0, 1);
        *(int *)(self + 8) = 0;
        return 1;
    }
    if (func_02006178()) {
        func_020060f4(&x, &y);
        dx = x - *(int *)(self + 0x24);
        sx = -(*(int *)(self + 0x10) + dx);
        dy = y - *(int *)(self + 0x28);
        sy = -(*(int *)(self + 0x14) + dy);
        *(volatile unsigned int *)0x04001018 =
            (sx & 0x1ff) | ((sy << 16) & 0x01ff0000);
        func_020221e0(6, dx);
        func_020221e0(7, dy);
    }
    if (*(int *)(self + 0xc)) {
        func_ov006_021cad9c(self);
        *(int *)(self + 0xc) = 0;
    }
    return 0;
}

