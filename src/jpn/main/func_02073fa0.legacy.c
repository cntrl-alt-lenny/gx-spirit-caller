extern int data_02101dc0;
extern char data_0219f098[], data_0219efd8[];
extern int func_02091734(char *a0, void *a1);
void func_02073fa0(void *value)
{
    data_02101dc0 = (int)value;
    func_02091734(data_0219f098, value);
    func_02091734(data_0219efd8, value);
}
