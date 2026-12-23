typedef struct state_t state_t;
typedef struct state_02001d98_t state_02001d98_t;
extern void func_02001d0c(state_t *, int, int);
extern void func_02001d68(int);
extern void func_02001d98(state_02001d98_t *, int);
extern void func_02004f58(int, char *, int, int, int, int);
extern int func_02005554(char *, int, int);
extern unsigned int func_02011b38(int);
extern int func_02019210(int);
extern char *func_0202c0c0(int id);
extern void *func_0208dd9c(void);
extern void func_02094504(int, void *, int);
extern int OS_SPrintf(char *, const char *, ...);
extern int func_ov006_021b6ad8(char *, int, int, int);
extern char *func_ov006_021b6be0(char *, int, int);
extern int func_ov006_021b6ca0(char *, int, int);
extern char data_ov006_0224f448[];
extern char data_02105989[];
extern char data_ov006_021ce07c[];
extern struct Mode { int pad; unsigned int chan:3; } data_02104f4c;
typedef struct { int cursor, start, c, d; } Entry;
typedef struct {
    char pad0[0x10];
    char state[0x34];
    char pad44[0x20];
    int selection;
    char pad68[0x34];
    Entry entries[2];
} List;

int func_ov006_021c4cc4(List *self) {
    char *base = data_ov006_0224f448;
    char *vram = (char *)func_0208dd9c() + 0x5440;
    char *p;
    enum { FIRST, SECOND } sel;
    int a, b, id, i, index, found;
    int x;
    char *s2;
    char *s1;
    char buf[64];

    func_02094504(0, vram, 0xc00);
    func_02001d0c((state_t *)self->state, 0x20, 0x12);
    sel = !self->selection ? FIRST : SECOND;
    if (sel != SECOND) return 1;

    a = self->entries[self->selection].start;
    b = self->entries[self->selection].cursor;
    if (!func_ov006_021b6ad8(base, sel, a + b, 0)) return 1;
    p = func_ov006_021b6be0(base, sel, a + b);
    found = 0;
    id = func_ov006_021b6ca0(base, sel, a + b);
    for (i = 0; i < 0x60; i++) {
        int n = func_02011b38(func_02019210(i)) - 1;
        if (n >= 0 && n == id) { index = i; found = 1; break; }
    }
    if (found) {
        func_02001d68((unsigned char)*p);
        func_02001d98((state_02001d98_t *)self->state, 5);
        s1 = func_0202c0c0(0x49c);
        if (index == 0) s2 = data_02105989;
        else s2 = func_0202c0c0(index + 0x578);
        if (data_02104f4c.chan == 0) {
            OS_SPrintf(buf, data_ov006_021ce07c, s1, s2);
            func_02004f58((int)self->state, buf, (int)vram, 6, 6, 12);
        } else {
            func_02004f58((int)self->state, s1, (int)vram, 6, 0, 12);
            x = 0xaa - func_02005554(s2, 12, 5);
            if (x < 1) x = 1;
            func_02004f58((int)self->state, s2, (int)vram, x, 12, 12);
        }
        func_02001d98((state_02001d98_t *)self->state, -1);
    }
    return 1;
}
