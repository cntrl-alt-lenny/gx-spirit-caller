typedef struct {
    char pad_00[0x14];
    void *unk_14;
    unsigned short unk_18;
    char pad_1a[1];
    signed char unk_1b;
} Ov004State_02293c44;

extern Ov004State_02293c44 *data_ov004_02293c44;

extern void func_ov004_021fa1c0(void *task, void *arg);
extern void func_ov004_02200aac(int index, void *task);
extern void *func_ov004_02200b60(int a, void (*func)(void *, void *), int b, int c);

void func_ov004_021fa508(void *task) {
    data_ov004_02293c44->unk_1b = -1;
    data_ov004_02293c44->unk_18++;
    if (data_ov004_02293c44->unk_18 < 0x78) {
        return;
    }
    func_ov004_02200aac(0, task);
    data_ov004_02293c44->unk_14 = func_ov004_02200b60(1, func_ov004_021fa1c0, 0, 0x78);
}
