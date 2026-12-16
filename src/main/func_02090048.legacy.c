extern void func_02093dc8(int a0);
extern void func_0208d3fc(int a0);
extern int data_0210249c;
extern int data_021a6344;
extern int data_021a6340;

void func_02090048(void) {
    if (data_0210249c != -1) {
        func_02093dc8(data_0210249c);
    }
    func_0208d3fc(data_021a6344);
    data_021a6344 = 0;
    data_021a6340 = 0;
}
