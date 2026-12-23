typedef struct {
    unsigned char unk_00[0xf4];
    unsigned char unk_f4;
} Ov004Work;

extern Ov004Work *func_ov004_021f8b00(void);
extern void func_ov004_021e3e68(int index);

void func_ov004_021e3e28(void)
{
    func_ov004_021e3e68(func_ov004_021f8b00()->unk_f4 + 2);
}
