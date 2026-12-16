typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { char _pad0[0x18]; unsigned int f_18; char _pad1[4]; unsigned int f_20; } state_02001d98_t;
extern void *func_0208dd9c(void);
extern void func_02094504(int, void *, int);
extern void func_02001d0c(state_t *, int, int);
extern void func_02001d68(int);
extern void func_02001d98(state_02001d98_t *, int);
extern void func_02004f58(int, int, int, int, int, int);
extern int func_ov006_021b6ad8(char *, int, int, int);
extern char *func_ov006_021b6be0(char *, int, int);
extern char data_ov006_0224f448[];
typedef struct { int a, start, c, d; } Entry;
typedef struct {
    char pad0[0x10];
    char state[0x34];
    char pad44[0x20];
    int selection;
    char pad68[0x34];
    Entry entries[2];
} List;
int func_ov006_021c4bd4(List *self) {
    char *base = func_0208dd9c();
    Entry *entry = &self->entries[self->selection];
    enum { FIRST, SECOND } sel;
    int i;
    int y;
    func_02094504(0, base + 0xc40, 0x4800);
    func_02001d0c((state_t *)self->state, 0x20, 0x12);
    sel = !self->selection ? FIRST : SECOND;
    for (i = 0, y = 9; i < 6; i++, y += 0x13) {
        int start = entry->start;
        if (func_ov006_021b6ad8(data_ov006_0224f448, sel, start + i, 0)) {
            char *text = func_ov006_021b6be0(data_ov006_0224f448, sel, start + i);
            func_02001d68(*(unsigned char *)text);
            func_02001d98((state_02001d98_t *)self->state, 5);
            func_02004f58((int)self->state, (int)(text + 1), (int)(base + 0xc40), 0x16, y, 0xc);
            func_02001d98((state_02001d98_t *)self->state, -1);
        }
    }
    return 1;
}
