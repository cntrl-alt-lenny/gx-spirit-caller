typedef struct {
    unsigned char unk_000[0x4f8];
    unsigned short unk_4f8[0x100];
} Ov004Work02293c30;

extern Ov004Work02293c30 *data_ov004_02293c30;

extern void *func_ov004_021ff9a0(int size, int align);
extern void func_020a6858(unsigned short *table, unsigned int polynomial);
extern int func_020444b0(int arg);

void func_ov004_021f8b28(void) {
    data_ov004_02293c30 = func_ov004_021ff9a0(0x6f8, 0x20);
    func_020a6858(data_ov004_02293c30->unk_4f8, 0xa001);
    func_020444b0((int)data_ov004_02293c30);
}
