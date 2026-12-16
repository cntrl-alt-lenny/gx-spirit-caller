typedef unsigned short u16;
typedef struct {
    u16 field0, status;
    char pad4[4];
    u16 event;
    char padA[6];
    u16 index;
} Event;
typedef struct {
    char pad0[10];
    u16 flags;
    char padC[20];
    int (*filter)(Event *);
    char pad24[20];
    void (*callback)(void *, ...);
} State;
extern State data_02191f40;
extern char data_020c6494[], data_020c64c4[], data_020c64f4[], data_020c6530[];
extern void func_0201f19c(int arg);
extern void func_0201f138(int index);
extern int func_0201f4d4(void);
extern int func_0209e91c(int arg, unsigned int index);
void func_0201f34c(Event *p) {
    u16 mask = 1 << p->index;
    int result;
    if (p->status != 0) {
        func_0201f19c(p->status);
        func_0201f138(9);
        return;
    }
    switch (p->event) {
    case 7:
        if (data_02191f40.callback != 0)
            data_02191f40.callback(data_020c6494, p->index);
        if (data_02191f40.filter != 0 && data_02191f40.filter(p) == 0) {
            result = func_0209e91c(0, p->index);
            if (result == 2) return;
            func_0201f19c(result);
            func_0201f138(9);
            return;
        }
        data_02191f40.flags |= mask;
        return;
    case 9:
        if (data_02191f40.callback != 0)
            data_02191f40.callback(data_020c64c4, p->index);
        data_02191f40.flags &= ~mask;
        return;
    case 26:
        if (data_02191f40.callback != 0)
            data_02191f40.callback(data_020c64f4, p->index);
        return;
    case 0:
        if (func_0201f4d4() == 0) func_0201f138(9);
        return;
    case 2:
        return;
    default:
        if (data_02191f40.callback != 0)
            data_02191f40.callback(data_020c6530, p->event);
        return;
    }
}
