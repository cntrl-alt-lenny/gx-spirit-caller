typedef struct {
    char pad[0x68];
    int handle, aux, busy, unk74;
    int x, y;
    char motion[0x18];
    unsigned low : 12;
    unsigned mode : 5;
    unsigned layer : 2;
    unsigned : 5;
    unsigned active : 1;
    unsigned : 4;
    unsigned visible : 1;
    unsigned : 2;
    int unk9c;
} state_021ac85c_t;

extern state_021ac85c_t data_ov000_021c9c18[];
extern int func_ov000_021acaac(int *obj);
extern void func_ov000_021ac85c(state_021ac85c_t *p);
extern void func_ov000_021acdc0(void *p, int a, int b);

int func_ov000_021b2220(void) {
    state_021ac85c_t *p = data_ov000_021c9c18;
    int i;
    for (i = 0; i < 2; i++) {
        if (p[i].busy)
            return 0;
    }
    for (i = 0; i < 2; p++, i++) {
        if (p->handle)
            func_ov000_021acaac((int *)p);
        func_ov000_021ac85c(p);
        p->x = 0x80 + i * 0xe000;
        p->y = (i + 1) << 9;
        p->active = 1;
        p->mode = 9;
        p->layer = 2;
        func_ov000_021acdc0(p, (i ? -256 : 256) << 12, 0);
        p->visible = 1;
    }
    return 1;
}
