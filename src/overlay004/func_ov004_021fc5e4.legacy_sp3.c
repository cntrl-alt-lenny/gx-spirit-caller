typedef struct {
    char unk_00[0x1e00];
    char unk_1e00[4];
} Work_021fc5e4;

extern Work_021fc5e4 *data_ov004_02293c68;
extern int func_020a05f8(void *p);
extern void func_ov004_021fcc10(int code);

int func_ov004_021fc5e4(void) {
    int result;

    result = func_020a05f8(data_ov004_02293c68->unk_1e00);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
