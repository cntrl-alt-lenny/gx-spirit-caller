extern int *func_0202c8e8(void);
extern int func_ov002_022b83b0(void *a, void *b, void *c);
extern void OS_SPrintf(char *buf, const char *fmt, ...);
extern int func_ov002_022a1674(void *p);
extern void Fill32(int v, void *dst, int n);
extern void func_020aad04(char *dst, char *src);
extern void func_02022b20(void *p);
extern void func_0202cc50(int a);
extern void func_0202cdd0(void);

extern char data_ov002_022d1a9c[];
extern char data_ov002_022ccad4[];
extern char data_ov002_022d10dc[];
extern struct { char pad[0x54]; unsigned short flags; } data_02104acc;

void func_ov002_022b51d4(int *obj, int idx) {
    char name[0x20];
    char buf[0x3c];

    if (func_0202c8e8()[0] == 0) {
        return;
    }
    if (idx >= 0) {
        func_ov002_022b83b0(data_ov002_022d1a9c, obj + 1, obj + 2);
    }
    if (idx >= 0 && idx != func_0202c8e8()[1]) {
        OS_SPrintf(name, data_ov002_022ccad4, idx);
        if (func_ov002_022a1674(data_ov002_022d10dc) != 0) {
            Fill32(0, buf, 0x3c);
            func_020aad04(buf + 4, name);
            *(int *)(buf + 0x24) = obj[1];
            *(int *)(buf + 0x28) = obj[2];
            func_02022b20(buf);
        }
    }
    func_0202cc50(idx);
    if (data_02104acc.flags & 0x800) {
        func_0202cdd0();
    }
}
