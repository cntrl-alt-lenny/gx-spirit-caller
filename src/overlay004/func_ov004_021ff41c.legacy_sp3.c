typedef struct {
    char unk000[0x788];
    int unk788;
    int unk78c[2];
} Work_02293c84;

extern Work_02293c84 *data_ov004_02293c84;
extern void func_ov004_021fdd38(int value, ...);
extern void func_ov004_021fe9cc(int value, ...);
extern void func_ov004_021ff92c(Work_02293c84 **p);

void func_ov004_021ff41c(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_ov004_021fdd38(data_ov004_02293c84->unk78c[i]);
    }
    func_ov004_021fe9cc(data_ov004_02293c84->unk788);
    func_ov004_021ff92c(&data_ov004_02293c84);
}
