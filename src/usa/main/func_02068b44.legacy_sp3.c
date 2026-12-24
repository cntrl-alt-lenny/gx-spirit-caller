extern void *data_0219ebe8;
extern int func_020545a0(void *p);
extern void func_02054610(void *a0);

void func_02068b44(int unused0) {
    if (data_0219ebe8 == 0) {
        return;
    }
    if (func_020545a0(data_0219ebe8) != 0) {
        return;
    }
    func_02054610(data_0219ebe8);
    data_0219ebe8 = 0;
}
