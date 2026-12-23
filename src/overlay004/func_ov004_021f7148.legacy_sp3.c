typedef struct {
    void *unk0;
    void *unk4;
} Ov004Pair;

extern Ov004Pair data_ov004_02293c20;
extern void func_020944a4(const void *src, void *dst, unsigned long size);
extern void func_ov004_02200aac(int idx, int value);

void func_ov004_021f7148(int value) {
    func_020944a4(data_ov004_02293c20.unk0, data_ov004_02293c20.unk4, 0x20);
    func_ov004_02200aac(1, value);
}
