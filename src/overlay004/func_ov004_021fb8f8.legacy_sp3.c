typedef struct {
    char unk_00[0x40];
    int state;
} Work_021fb8f8;

extern Work_021fb8f8 *data_ov004_02293c68;
extern void func_02093bfc(void);
extern int func_0209efe8(int a0);
extern void func_ov004_021fc2e8();
extern void func_ov004_021fcc30(int state);

int func_ov004_021fb8f8(void) {
    if (data_ov004_02293c68->state != 1) {
        func_02093bfc();
    }
    func_ov004_021fcc30(3);
    if (func_0209efe8((int)func_ov004_021fc2e8) == 2) {
        return 1;
    }
    func_ov004_021fcc30(9);
    return 0;
}
