extern char *func_ov004_021e3b58(char *name);
extern void *func_ov004_021fdd74(char *name, int *size, int mode);
extern void func_02092904(void *p, int n);
extern void func_ov004_021fdd38(int value, ...);

void func_ov004_021e3b10(char *name, void (*callback)(void *buf, int arg, int size))
{
    int size;
    void *buf;

    buf = func_ov004_021fdd74(func_ov004_021e3b58(name), &size, 4);
    func_02092904(buf, size);
    callback(buf, 0, size);
    func_ov004_021fdd38((int)buf);
}
