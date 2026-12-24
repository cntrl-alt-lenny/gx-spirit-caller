typedef struct {
    char pad[0x14];
    void (*callback)(int, int, int);
    int arg;
} State;
extern State *gDwcLogin;
extern void func_0204520c(int a0, int a1);
extern void func_02047fb8(void);

void func_02048040(int a0, int a1) {
    if (gDwcLogin == 0) return;
    if (a0 == 0) return;
    func_0204520c(a0, a1);
    if (gDwcLogin->callback != 0) {
        gDwcLogin->callback(a0, 0, gDwcLogin->arg);
    }
    func_02047fb8();
}
