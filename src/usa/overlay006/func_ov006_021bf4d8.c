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
extern void *func_0208dcb4(void);
extern void func_02094410(int value, void *dest, int size);
extern int func_ov006_021bd5b0(Ov006Work *obj, int sel);
extern unsigned short func_ov006_021b6c1c(Deck *p, int sel, int idx, int flag);
extern unsigned int func_0202b678(int id);
extern void func_02001d48(int arg);
extern void func_02001d78(state_02001d98_t *p, int v);
extern int func_020092ac(unsigned int bit);
extern int func_0202bbac(int a);
extern char *func_0202c06c(int id);
extern char *func_0202c3f8(int idx);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void func_02004f3c(void *a, char *text, int c, int d, int e, int f);
extern int func_02005538(char *text, int a1, int a2);
extern Deck data_ov006_0224f328;
extern char data_ov006_021cdc08[];
extern struct { int pad; unsigned int mode:3; } data_02104e6c;

int func_ov006_021bf4d8(Ov006Work *w) {
    Deck *deck = &data_ov006_0224f328;
    int buf = (int)func_0208dcb4() + 0x40;
    Ov006Slot *slot = &w->slots[w->sel];
    char *s1;
    char *s2;
    unsigned int type;
    int idx, card;
    int x, width;
    char text[64];

    if (w->state != 6) return 1;
    func_02094410(0, (void *)(buf + 0x5400), 0x1000);
    if (deck->busy != 0) return 1;
    idx = func_ov006_021bd5b0(w, w->sel);
    if (idx < 0) return 1;
    card = func_ov006_021b6c1c(deck, w->sel, idx, slot->flag);
    if (card == 0) return 1;
    type = func_0202b678(card);
    func_02001d48(data_02104e6c.mode);
    func_02001d78(&w->text, 5);
    if (type != 0 && (func_020092ac(type - 1) != 0 || func_0202bbac(card) != 0)) {
        s1 = func_0202c06c(0x49b);
        s2 = func_0202c3f8(type);
    } else {
        s1 = 0;
        s2 = 0;
    }
    if (data_02104e6c.mode == 0 && s1 != 0 && s2 != 0) {
        OS_SPrintf(text, data_ov006_021cdc08, s1, s2);
        func_02004f3c(&w->text, text, buf, 6, 0xb1, 12);
    }
    if (data_02104e6c.mode != 0 && s1 != 0 && s2 != 0) {
        width = func_02005538(s1, 12, 5);
        x = 6;
        if (x + width > 0xae) {
            x = 0xae - width;
            if (x < 1) {
                x = 1;
                func_02001d78(&w->text, 4);
            }
        }
        func_02004f3c(&w->text, s1, buf, x, 0xaa, 12);
        func_02001d78(&w->text, 5);
        x = 0xaa - func_02005538(s2, 12, 5);
        if (x < 1) x = 1;
        func_02004f3c(&w->text, s2, buf, x, 0xb6, 12);
    }
    func_02001d78(&w->text, -1);
    return 1;
}
