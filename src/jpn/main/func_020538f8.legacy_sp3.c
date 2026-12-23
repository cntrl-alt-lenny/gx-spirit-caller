typedef struct {
    int x0;
    char pad4[8];
    unsigned char xc;
    char padd[0x3f];
    int x4c;
    int x50;
    int x54;
} State;
extern State data_0219e394;
extern char data_0219e354[];
extern signed char data_0219e314[];
extern char data_020ff9fc[];
extern unsigned char data_0219e398[];
extern char data_0219e3a5[];
extern char *func_020aad04(char *dst, const char *src);
extern void func_020552ac(void);
extern int func_020a9698(char *dst, const char *fmt, ...);
extern int func_02053a40(int name, int port, unsigned char *addr);
extern int func_02054e18(int unused0, int unused1, int unused2);
extern int func_020aace8(const char *s);
extern void *func_020a7274(void *dst, signed char *src, int count);
extern void func_020539f0(void);
void func_020538f8(char *name) {
    char buf[0x40];
    int c;
    int len;
    func_020aad04(data_0219e354, name);
    data_0219e394.x0 = -1;
    func_020552ac();
    c = data_0219e314[0];
    if (c == 0) {
        func_020a9698(buf, data_020ff9fc, name);
    }
    if (func_02053a40((int)(c ? (char *)data_0219e314 : buf), 0x6cfc, data_0219e398) == 0) return;
    data_0219e394.x0 = func_02054e18(2, 2, 0);
    if (data_0219e394.x0 == -1) return;
    data_0219e394.xc = 9;
    len = func_020aace8(name);
    func_020a7274(data_0219e3a5, (signed char *)name, len + 1);
    data_0219e394.x4c = len + 6;
    func_020539f0();
    data_0219e394.x54 = 0;
}
