typedef struct {
    int unk0;
    int unk4;
} Data02293b40;

extern Data02293b40 data_ov004_02293b40;

void func_ov004_021e7944(int a, int b)
{
    data_ov004_02293b40.unk0 = a;
    data_ov004_02293b40.unk4 = b;
}
