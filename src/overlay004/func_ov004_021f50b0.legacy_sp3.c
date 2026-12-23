typedef struct {
    unsigned char pad_00[0x1d];
    unsigned char unk_1d;
} Ov004State_021f50b0;

extern Ov004State_021f50b0 *data_ov004_02293bf4;
extern void *func_ov004_021ff97c(int size, int align);
extern void func_ov004_021f4f98(void);
extern void func_ov004_021e3e68(int a);
extern void func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3ac0(int a);
extern void func_ov004_021f4e7c(void);
extern void func_ov004_021f47f8(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f4e20(void);

void func_ov004_021f50b0(void)
{
    data_ov004_02293bf4 = func_ov004_021ff97c(0x20, 4);
    data_ov004_02293bf4->unk_1d = 0;
    func_ov004_021f4f98();
    func_ov004_021e3e68(1);
    func_ov004_021e3834(0x2f, -1, 0);
    func_ov004_021e3ac0(0);
    func_ov004_021f4e7c();
    func_ov004_021f47f8();
    func_ov004_021e7958(func_ov004_021f4e20);
}
