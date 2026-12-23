typedef struct {
    int a;
    int b;
} Pair_02001a34;

typedef struct {
    char pad[0xb4];
    void *f_b4;
} State_02001a34;

extern Pair_02001a34 data_02102c24[];
extern Pair_02001a34 data_020b45ec[];
extern char data_020c3d44[];
extern char data_020c3d54[];
extern State_02001a34 data_02102b9c;
extern void func_02001b84(void);
extern void func_02098294(void *p);
extern int func_02006bf0(void *buf, int a, int b);
extern int OS_SPrintf(char *buf, const char *fmt, ...);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(int h);
extern void func_0209445c(int a, void *b, int n);

void func_02001a14(int mask) {
    char buf[32];
    char date[0x48];
    int i;
    int h;

    func_02001b84();
    for (i = 0; i < 5; i++) {
        if ((mask >> i) & 1) {
            func_02098294(date);
            OS_SPrintf(buf, data_020c3d44, data_020b45ec[i].a);
            data_02102c24[i].a = func_02006bf0(buf, 4, 2);
        }
    }
    if (data_02102b9c.f_b4 != 0) {
        return;
    }
    data_02102b9c.f_b4 = Task_PostLocked(0x1000, 4, 2);
    h = func_02006bf0(data_020c3d54, 4, 2);
    func_0209445c(h, data_02102b9c.f_b4, 0x1000);
    Task_InvokeLocked(h);
}
