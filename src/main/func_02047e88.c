/* func_02047e88: thunk — `func_02047de8(a, b, &DwcLogin_HandleGpConnect, 2)`. */

extern void func_02047de8(int a, int b, void *fn, int d);
extern void DwcLogin_HandleGpConnect(void *pp, void *res, void *user);

void func_02047e88(int a, int b, int unused, int d) {
    func_02047de8(a, b, (void *)DwcLogin_HandleGpConnect, 2);
}
