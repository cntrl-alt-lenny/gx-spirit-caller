typedef struct {
    unsigned char unk_00[0x1d];
    unsigned char count;
} Work;

extern Work *data_ov004_02293c44;
extern void func_ov004_02200acc(void *obj, void (*func)(void *));
extern void func_ov004_021fa130(void *obj);

void func_ov004_021fa1c0(void *obj) {
    data_ov004_02293c44->count++;
    if (data_ov004_02293c44->count < 8) {
        return;
    }
    func_ov004_02200acc(obj, func_ov004_021fa130);
}
