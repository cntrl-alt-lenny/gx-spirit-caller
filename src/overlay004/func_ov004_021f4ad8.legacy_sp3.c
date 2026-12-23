typedef struct {
    unsigned char pad_00[0x1d];
    unsigned char unk_1d;
} Ov004State_021f4ad8;

extern Ov004State_021f4ad8 *data_ov004_02293bf4;
extern void func_ov004_021f92a4(void);
extern void func_ov004_021e3620(void);
extern int func_ov004_021feaa8(int a);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f4a40(void);

void func_ov004_021f4ad8(void)
{
    if (data_ov004_02293bf4->unk_1d == 2) {
        func_ov004_021f92a4();
    }
    func_ov004_021e3620();
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021f4a40);
}
