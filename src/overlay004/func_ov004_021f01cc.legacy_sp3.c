typedef struct {
    char pad_00[0xc];
    int unk_0c;
} Ov004State_02293bd4;

extern Ov004State_02293bd4 *data_ov004_02293bd4;

extern int func_ov004_021fa838(void);
extern int func_ov004_021f8be8(void *a0);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021f711c(int value);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f01a0(void);

void func_ov004_021f01cc(void)
{
    if (func_ov004_021fa838() != 0) {
        return;
    }
    func_ov004_021f8be8((void *)6);
    func_ov004_021fa84c();
    func_ov004_021f711c(data_ov004_02293bd4->unk_0c);
    func_ov004_021e7958(func_ov004_021f01a0);
}
