/* func_02077a74: now = func_0209bdac(date, time) + 0x386d4380 (a fixed epoch offset). */
extern void func_0209bb2c(void *a);
extern void func_0209ba6c(void *b);
extern int func_0209bdac(void *a, void *b);

int func_02077a74(void) {
    char date[16];
    char time[12];
    func_0209bb2c(date);
    func_0209ba6c(time);
    return func_0209bdac(date, time) + 0x386d4380;
}
