extern void func_02093720(int unused0);
extern int func_02095250(void);
extern void func_02095390(int dummy, void *arg1);
extern int func_02096318(int bit, int idx);
extern void func_02096340(int slot, int value);

void func_02095324(void) {
    func_02096340(7, (int)func_02095390);
    if (func_02095250() == 0) {
        return;
    }
    if (func_02096318(7, 1) != 0) {
        return;
    }
    do {
        func_02093720(100);
    } while (func_02096318(7, 1) == 0);
}
