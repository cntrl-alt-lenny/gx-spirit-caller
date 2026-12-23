typedef struct {
    char pad[0x14];
    void (*callback)(int, int, int);
    int arg;
} State;
extern State *data_0219db98;
extern void func_0204520c(int a0, int a1);
extern void func_02047fb8(void);

void func_02048040(int a0, int a1) {
    if (data_0219db98 == 0) return;
    if (a0 == 0) return;
    func_0204520c(a0, a1);
    if (data_0219db98->callback != 0) {
        data_0219db98->callback(a0, 0, data_0219db98->arg);
    }
    func_02047fb8();
}
