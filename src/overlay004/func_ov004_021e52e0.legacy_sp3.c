typedef struct {
    char unk_000[0x11d];
    unsigned char unk_11d;
} Ov004Work;

extern Ov004Work *data_ov004_02293b1c;
extern void func_ov004_021e4aec(int mode);
extern void func_ov004_021f8be8(int arg);

void func_ov004_021e52e0(void) {
    func_ov004_021e4aec(data_ov004_02293b1c->unk_11d == 2 ? 0 : 2);
    func_ov004_021f8be8(1);
}
