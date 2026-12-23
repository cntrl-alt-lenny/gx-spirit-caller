typedef struct {
    char unk_0[0xa90];
    unsigned char unk_a90;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

extern void func_ov004_021fcf58(void);
extern int func_ov004_021fcfa4(int a);
extern void func_ov004_021fbba8(int (*callback)(int a));

void func_ov004_021fd220(void) {
    func_ov004_021fcf58();
    func_ov004_021fbba8(func_ov004_021fcfa4);
    data_ov004_02293c6c->unk_a90 = 8;
}
