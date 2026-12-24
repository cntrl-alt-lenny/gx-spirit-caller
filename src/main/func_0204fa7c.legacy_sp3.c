extern void *DwcMatch_GetWork(void);
extern void func_0204f9cc(void);
typedef struct {
    unsigned char pad[0x24];
    int a[32];
    unsigned short b[40];
    int c[71];
    int d[32];
    unsigned short e[32];
    unsigned char f[32];
    unsigned int mask;
} State;
int func_0204fa7c(int index, int count) {
    int result;
    int i;
    if (!DwcMatch_GetWork()) return 0;
    result = ((State *)DwcMatch_GetWork())->c[index];
    ((State *)DwcMatch_GetWork())->mask &= ~(1 << ((State *)DwcMatch_GetWork())->f[index]);
    func_0204f9cc();
    if (index < count - 1) {
        for (i = 0; i < count - index - 1; i++) {
            ((State *)DwcMatch_GetWork())->a[index + i] = ((State *)DwcMatch_GetWork())->a[index + i + 1];
            ((State *)DwcMatch_GetWork())->b[index + i] = ((State *)DwcMatch_GetWork())->b[index + i + 1];
            ((State *)DwcMatch_GetWork())->c[index + i] = ((State *)DwcMatch_GetWork())->c[index + i + 1];
            ((State *)DwcMatch_GetWork())->d[index + i] = ((State *)DwcMatch_GetWork())->d[index + i + 1];
            ((State *)DwcMatch_GetWork())->e[index + i] = ((State *)DwcMatch_GetWork())->e[index + i + 1];
            ((State *)DwcMatch_GetWork())->f[index + i] = ((State *)DwcMatch_GetWork())->f[index + i + 1];
        }
    }
    if (count > 0) {
        ((State *)DwcMatch_GetWork())->a[count-1] = 0;
        ((State *)DwcMatch_GetWork())->b[count-1] = 0;
        ((State *)DwcMatch_GetWork())->c[count-1] = 0;
        ((State *)DwcMatch_GetWork())->d[count-1] = 0;
        ((State *)DwcMatch_GetWork())->e[count-1] = 0;
        ((State *)DwcMatch_GetWork())->f[count-1] = 0;
    }
    return result;
}
