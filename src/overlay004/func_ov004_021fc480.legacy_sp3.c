typedef struct {
    char unk_00[0x40];
    int state;
    char unk_44[0x1e00 - 0x44];
    char unk_1e00[4];
} Work_021fc480;

extern Work_021fc480 *data_ov004_02293c68;
/* returns a result in r0 that this caller reads */
extern int func_020a05f8(void *p);
extern void func_ov004_021fcc10(int code);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fc480(void) {
    int result;

    if (data_ov004_02293c68->state != 6) {
        return 0;
    }
    func_ov004_021fcc30(3);
    result = func_020a05f8(data_ov004_02293c68->unk_1e00);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
