typedef struct {
    int w0;
    int *p;
} Slot;

extern char *data_020be688[];
extern char data_020c6a3c[];
extern char data_020c6a50[];
extern char data_020c6a64[];
extern Slot data_0219a85c;
extern int func_0202c374(int a);
extern int *func_02006bf0(char *a, int b, int c);
extern void OS_SPrintf(char *buf, char *fmt, char *arg);

void func_0202c21c(int a) {
    char b1[0x20];
    char b2[0x20];
    char b3[0x20];
    char *s;
    func_0202c374(a);
    if (a < 0) {
        return;
    }
    s = data_020be688[a];
    OS_SPrintf(b1, data_020c6a3c, s);
    data_0219a85c.p[0] = (int)func_02006bf0(b1, 4, 0);
    OS_SPrintf(b2, data_020c6a50, s);
    data_0219a85c.p[1] = (int)func_02006bf0(b2, 4, 0);
    OS_SPrintf(b3, data_020c6a64, s);
    data_0219a85c.p[2] = (int)func_02006bf0(b3, 4, 0);
}
