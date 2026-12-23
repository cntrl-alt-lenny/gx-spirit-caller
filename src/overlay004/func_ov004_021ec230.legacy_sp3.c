extern int data_ov004_02293ba4;

extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ec1c0(void);
extern void func_ov004_021feaa8(int a);
extern void func_ov004_02200aa0(int a, int b);

void func_ov004_021ec230(void) {
    int handle;

    func_ov004_021e3620();
    handle = data_ov004_02293ba4;
    if (handle != 0) {
        func_ov004_02200aa0(1, handle);
    }
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021ec1c0);
}
