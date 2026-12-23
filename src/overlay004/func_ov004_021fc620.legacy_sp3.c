typedef struct {
    char unk_00[0x1e00];
    char unk_1e00[4];
} Work_021fc620;

extern Work_021fc620 *data_ov004_02293c68;
/* returns a result in r0 that this caller reads */
extern int func_020a0604(void *p, int port);
extern void func_ov004_021fcc10(int code);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fc620(void) {
    int result;

    func_ov004_021fcc30(6);
    result = func_020a0604(data_ov004_02293c68->unk_1e00, 0xd);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
