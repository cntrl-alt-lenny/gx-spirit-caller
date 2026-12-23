extern char *data_ov004_02293cb0;

extern void func_02092904(void *p, int size);
extern void func_0208fe58(void *dst, int src, unsigned int n);
extern void func_0208fdf0(void *dst, int off, unsigned int len);

void func_ov004_022003d0(void) {
    func_02092904(data_ov004_02293cb0, 0x800);
    func_0208fe58(data_ov004_02293cb0, 0, 0x400);
    func_0208fdf0(data_ov004_02293cb0 + 0x400, 0, 0x400);
}
