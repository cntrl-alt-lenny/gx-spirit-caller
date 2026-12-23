typedef struct {
    unsigned char unk_00[0xe7];
    unsigned char unk_e7;
    unsigned char unk_e8[0x18];
} Ov004Entry02293c30;

extern Ov004Entry02293c30 *data_ov004_02293c30;
extern void func_020945f4(void *dst, int val, int size);
extern void func_ov004_021f8034(int index);

void func_ov004_021f8254(int index) {
    Ov004Entry02293c30 *entry = &data_ov004_02293c30[index];
    func_020945f4(entry, 0, 0xef);
    entry->unk_e7 = 0xff;
    func_ov004_021f8034(index);
}
