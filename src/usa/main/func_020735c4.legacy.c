extern int data_0219ee3c;
extern void func_02073650(int value);
extern void *func_02073750(int arg0);
extern void func_02091680(int duration);
void *func_020735c4(int value)
{
    unsigned int outer;
    unsigned int inner;
    for (outer = 0; outer < 8; outer++) {
        func_02073650(value);
        for (inner = 0; inner < 20; inner++) {
            void *result;
            if (data_0219ee3c == 0) return 0;
            func_02091680(100);
            result = func_02073750(value);
            if (result != 0) return result;
        }
    }
    return 0;
}
