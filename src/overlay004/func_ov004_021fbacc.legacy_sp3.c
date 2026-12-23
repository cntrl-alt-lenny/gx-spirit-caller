typedef struct {
    char unk_0[0x13e0];
    char unk_13e0[0x820];
    char unk_1c00[4];
} Work;

extern Work *data_ov004_02293c68;
extern void (*data_ov004_02293c64)(int level, const char *format, ...);
extern char data_ov004_0220b2f0[];
extern char data_ov004_0220b320[];

extern int func_0209ffa8(void *state, void *out, void *block);
extern void func_ov004_021fcc10(int value);

int func_ov004_021fbacc(void *out) {
    int result = func_0209ffa8(data_ov004_02293c68->unk_13e0, out, data_ov004_02293c68->unk_1c00);
    if (result == 7) {
        if (data_ov004_02293c64 != 0) {
            data_ov004_02293c64(0x8000000, data_ov004_0220b2f0);
        }
        return 0;
    }
    if (result == 5) {
        if (data_ov004_02293c64 != 0) {
            data_ov004_02293c64(0x8000000, data_ov004_0220b320);
        }
        func_ov004_021fcc10(result);
        return 0;
    }
    if (result == 0) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
