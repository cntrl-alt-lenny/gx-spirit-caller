extern int func_0202b4a0(int, unsigned short *);
extern void func_020a96c4(void *, int, int, void *);
extern unsigned short func_02005a44(void *, unsigned short, int, void *);
extern int func_ov006_021b833c(void *, int, int);
extern unsigned short func_ov006_021b8e88(char *, int);
extern int func_ov006_021b7140(void *, int, int, unsigned short, int);
extern int func_ov006_021b7ab0(char *, int);
extern int func_ov006_021b9b88(unsigned short *, unsigned short *);

int func_ov006_021b8d4c(char *self, int arg, int test, int update)
{
    int i;
    if (test) {
        *(int *)(self + 0xca94) = func_0202b4a0(arg, 0) != 0;
        return 1;
    }
    *(int *)(self + 0xca94) = func_0202b4a0(arg, *(unsigned short **)(self + 0xca90));
    func_020a96c4(*(unsigned short **)(self + 0xca90), *(int *)(self + 0xca94), 2, func_ov006_021b9b88);
    *(int *)(self + 0xca94) = func_02005a44(*(unsigned short **)(self + 0xca90), (unsigned short)*(int *)(self + 0xca94), 2, func_ov006_021b9b88);
    if (update) {
        func_ov006_021b833c(self, 4, 0);
        for (i = 0; i < *(int *)(self + 0xca94); i++) {
            if (i >= 64) break;
            func_ov006_021b7140(self, 4, -1, func_ov006_021b8e88(self, i), 1);
        }
        *(unsigned short *)(self + 0x8168) = *(int *)(self + 0xca94);
        *(unsigned short *)(self + 0x8172) = *(int *)(self + 0xca94);
        func_ov006_021b7ab0(self, 4);
    }
    return 1;
}
