typedef struct {
    char unk_0[0x40];
    unsigned int state;
    char unk_44[0xf80 - 0x44];
    char unk_f80[0x1060 - 0xf80];
    char unk_1060[0x12a0 - 0x1060];
    int unk_12a0;
    int unk_12a4;
} Work;

extern Work *data_ov004_02293c68;

/* callee's C definition returns void, but the original reads r0 after the call */
extern int func_0209f404(void (*a0)(void *), void *a1, int a2, void *a3, unsigned short a4, unsigned short a5);
extern void func_ov004_021fc668(void *arg);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fc7c4(void) {
    int result;

    if (data_ov004_02293c68->state - 4 <= 2) {
        return 1;
    }
    func_ov004_021fcc30(4);
    result = func_0209f404(func_ov004_021fc668, data_ov004_02293c68->unk_1060,
                           (unsigned short)data_ov004_02293c68->unk_12a4, data_ov004_02293c68->unk_f80,
                           data_ov004_02293c68->unk_12a0, 1);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
