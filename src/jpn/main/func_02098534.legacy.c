extern int data_021a823c;
extern void func_0209bf00(unsigned short v);
extern void func_0209bf20(unsigned short v);

int func_02098534(int unused, int cmd) {
    switch (cmd) {
    case 9:
        func_0209bf20(data_021a823c);
        return 0;
    case 10:
        func_0209bf00(data_021a823c);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}
