typedef struct { char _pad0[0x18]; unsigned int f_18; char _pad1[4]; unsigned int f_20; } state_02001d98_t;
typedef struct { int f0,f4,f8,fc,f10,pad14,pad18,pad1c; unsigned flag:1; unsigned rest:31; } Ov006Slot;
typedef struct { char pad[0x6240]; int busy; } Deck;
typedef struct {
    int f0;
    state_02001d98_t text;
    char pad28[0x40 - 0x28];
    int state;
    char pad44[0x50 - 0x44];
    int sel;
    char pad54[0xa0 - 0x54];
    Ov006Slot slots[5];
} Ov006Work;
extern void *func_0208dd9c(void);
extern void func_02094504(int value, void *dest, int size);
extern int func_ov006_021bd6bc(Ov006Work *obj, int sel);
extern unsigned short func_ov006_021b6d1c(Deck *p, int sel, int idx, int flag);
extern unsigned int func_0202b6cc(int id);
extern void func_02001d68(int arg);
extern void func_02001d98(state_02001d98_t *p, int v);
extern int func_020092c8(unsigned int bit);
extern int func_0202bc00(int a);
extern char *func_0202c0c0(int id);
extern char *func_0202c44c(int idx);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void func_02004f58(void *a, char *text, int c, int d, int e, int f);
extern int func_02005554(char *text, int a1, int a2);
extern Deck data_ov006_0224f448;
extern char data_ov006_021cdd28[];
extern struct { int pad; unsigned int mode:3; } data_02104f4c;

int func_ov006_021bf5e4(Ov006Work *w) {
    Deck *deck = &data_ov006_0224f448;
    int buf = (int)func_0208dd9c() + 0x40;
    Ov006Slot *slot = &w->slots[w->sel];
    char *s1;
    char *s2;
    unsigned int type;
    int idx, card;
    int x, width;
    char text[64];

    if (w->state != 6) return 1;
    func_02094504(0, (void *)(buf + 0x5400), 0x1000);
    if (deck->busy != 0) return 1;
    idx = func_ov006_021bd6bc(w, w->sel);
    if (idx < 0) return 1;
    card = func_ov006_021b6d1c(deck, w->sel, idx, slot->flag);
    if (card == 0) return 1;
    type = func_0202b6cc(card);
    func_02001d68(data_02104f4c.mode);
    func_02001d98(&w->text, 5);
    if (type != 0 && (func_020092c8(type - 1) != 0 || func_0202bc00(card) != 0)) {
        s1 = func_0202c0c0(0x49b);
        s2 = func_0202c44c(type);
    } else {
        s1 = 0;
        s2 = 0;
    }
    if (data_02104f4c.mode == 0 && s1 != 0 && s2 != 0) {
        OS_SPrintf(text, data_ov006_021cdd28, s1, s2);
        func_02004f58(&w->text, text, buf, 6, 0xb1, 12);
    }
    if (data_02104f4c.mode != 0 && s1 != 0 && s2 != 0) {
        width = func_02005554(s1, 12, 5);
        x = 6;
        if (x + width > 0xae) {
            x = 0xae - width;
            if (x < 1) {
                x = 1;
                func_02001d98(&w->text, 4);
            }
        }
        func_02004f58(&w->text, s1, buf, x, 0xaa, 12);
        func_02001d98(&w->text, 5);
        x = 0xaa - func_02005554(s2, 12, 5);
        if (x < 1) x = 1;
        func_02004f58(&w->text, s2, buf, x, 0xb6, 12);
    }
    func_02001d98(&w->text, -1);
    return 1;
}
