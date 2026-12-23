struct Obj {
    unsigned char unk_00[0xf4];
    unsigned char unk_f4;
};

extern struct Obj *func_ov004_021f8b00(void);
extern void func_ov004_021e3e68(int idx);

void func_ov004_021e3e48(void)
{
    func_ov004_021e3e68(func_ov004_021f8b00()->unk_f4 + 5);
}
