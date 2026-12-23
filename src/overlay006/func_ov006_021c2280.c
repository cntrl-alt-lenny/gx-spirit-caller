typedef struct { int a, b, count; unsigned int enabled:1; unsigned int rest:31; } Record;
typedef struct { int a, b, c, d; } Quad;
typedef struct {
    int *res0, *res4, *res8, *resC;
    int pad10[15];
    int f4c, f50, f54;
    int kind, f5c, f60, index, enabled, f6c, restore;
    int changed, closing, pending, p80;
    char *p84;
    int hit0, hit1, hit2, sum, hover;
    Record rec[2];
    char text[125][32];
} State;
typedef State Ov006GuardS;
typedef State List;
typedef enum { FIRST, SECOND } Selection;

extern void *func_020211c8(unsigned int *a0);
extern int func_0202147c(int *p);
extern int func_020212cc(void *p);
extern int func_0202227c(int idx, int b);
extern int func_ov006_021b5f60(char *base);
extern int func_ov006_021b6bac(char *base, int sel);
extern char *func_ov006_021b6be0(char *base, int sel, int idx);
extern int func_ov006_021c31d0(Ov006GuardS *self);
extern int func_ov006_021c3714(State *self, int first, int second, int third);
extern int func_ov006_021c3c78(State *self, int enabled);
extern int func_ov006_021c426c(char *self);
extern int func_ov006_021c48e0(char *self);
extern int func_ov006_021c4b20(int *obj);
extern int func_ov006_021c4bd4(List *self);
extern int func_ov006_021c4cc4(List *self);
extern int func_ov006_021c4ec4(char *a);
extern unsigned int data_020fb5c0[], data_020fb980[], data_020fc160[];
extern int data_ov006_0225cb7c[];
extern struct { char pad[0x10]; Quad records[2]; } data_ov006_0225cb88;
extern struct { char pad[0x9c]; Quad records[2]; } data_ov006_0225cbb8;
extern short data_ov006_021cde2c[][2];
extern char data_ov006_0224f448[];

int func_ov006_021c2280(State *self) {
    int i;
    char *text;
    char *base;

    self->enabled = 0;
    self->changed = 0;
    self->closing = 0;
    self->f4c = 0;
    if (self->restore) {
        data_ov006_0225cb7c[37] = data_ov006_0225cb7c[3];
        data_ov006_0225cb7c[40] = data_ov006_0225cb7c[6];
        data_ov006_0225cb7c[38] = data_ov006_0225cb7c[4];
        data_ov006_0225cb7c[39] = data_ov006_0225cb7c[5];
        for (i = 0; i < 2; i++) {
            data_ov006_0225cbb8.records[i].a = data_ov006_0225cb88.records[i].a;
            data_ov006_0225cbb8.records[i].b = data_ov006_0225cb88.records[i].b;
            data_ov006_0225cbb8.records[i].c = data_ov006_0225cb88.records[i].c;
            data_ov006_0225cbb8.records[i].d = data_ov006_0225cb88.records[i].d;
        }
    } else {
        int count;
        long side; /* long, not int: an int counter swaps r7 and r8 in this loop */

        self->index = 0;
        count = (data_ov006_021cde2c[self->kind][0] == 2) ? 2 : 1;
        for (side = 0; side < count; side++) {
            Selection sel;
            Record *rec = &self->rec[side];
            self->rec[side].a = 0;
            self->rec[side].b = 0;
            sel = side != 0 ? SECOND : FIRST;
            if (sel == FIRST) self->rec[side].count = 50;
            else self->rec[side].count = func_ov006_021b6bac(data_ov006_0224f448, 1);
            rec->enabled = self->rec[side].count > 6 ? 1 : 0;
        }
    }
    if (self->res8 == 0) {
        self->res8 = func_020211c8(data_020fb5c0);
        func_0202147c(self->res8);
    }
    if (self->res0 != 0) {
        func_020212cc(self->res0);
        self->res0 = 0;
    }
    if (self->res4 == 0) {
        self->res4 = func_020211c8(data_020fb980);
        func_0202147c(self->res4);
    }
    if (self->resC == 0) {
        self->resC = func_020211c8(data_020fc160);
        func_0202147c(self->resC);
    }
    text = self->text[0];
    for (i = 0; i < 125; i++) {
        text[0] = 0;
        func_0202227c(i, (int)text);
        text += 32;
    }
    base = data_ov006_0224f448;
    func_ov006_021b5f60(base);
    func_ov006_021c31d0(self);
    func_ov006_021c3714(self, 1, 1, 1);
    func_ov006_021c3c78(self, 1);
    func_ov006_021c426c((char *)self);
    func_ov006_021c48e0((char *)self);
    func_ov006_021c4b20((int *)self);
    func_ov006_021c4bd4(self);
    func_ov006_021c4cc4(self);
    func_ov006_021c4ec4((char *)self);
    if (self->kind == 6) {
        self->pending = 7;
        self->p80 = 12;
        self->p84 = func_ov006_021b6be0(base, 3, 0);
    }
    return 1;
}
