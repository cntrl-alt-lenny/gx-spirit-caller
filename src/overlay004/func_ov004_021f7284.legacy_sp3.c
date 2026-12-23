extern void **data_ov004_02293c1c;
extern void func_ov004_02200aa0(int id, void *ptr);
extern void func_ov004_021ff92c(void **slot);

void func_ov004_021f7284(void)
{
    func_ov004_02200aa0(1, *data_ov004_02293c1c);
    func_ov004_021ff92c((void **)&data_ov004_02293c1c);
}
