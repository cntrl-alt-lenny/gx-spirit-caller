typedef struct {
    void *task;
    unsigned char buf[0x600];
    unsigned char flag_604;
} Ov004Work;

extern Ov004Work *data_ov004_02293c1c;

extern void *func_ov004_021ff97c(int size, int align);
extern void func_02094550(void *src, void *dst, int size);
extern void func_ov004_021f71b4(void);
extern void *func_ov004_02200b60(int a0, void (*a1)(void), int a2, int a3);

void func_ov004_021f72b4(void *src) {
    data_ov004_02293c1c = func_ov004_021ff97c(0x608, 4);
    func_02094550(src, data_ov004_02293c1c->buf, 0x600);
    data_ov004_02293c1c->task = func_ov004_02200b60(1, func_ov004_021f71b4, 0, 0x78);
}
