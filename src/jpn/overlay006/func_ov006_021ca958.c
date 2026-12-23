typedef struct { int key; int val; int pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
extern int func_0202160c(Obj *o, int key, int idx);
extern void func_0202165c(void *p, int index, int value);

typedef struct {
    Obj *obj;
    char pad04[0x54];
    int width, height, count, pad64, selected;
    char pad6c[0xc];
    int x, y, pad80, pad84, pressed;
} Self;

int func_ov006_021ca958(Self *self) {
    void *h;
    int flags, i, y, count, x;
    i = 0;
    count = self->count;
    for (; i < 2; i++) {
        int state;
        h = (void *)func_0202160c(self->obj, 5, i);
        x = self->x + (self->width * 8) / 2 + ((1 - count + i * 2) * 64) / 2;
        flags = 0;
        if (i < count) flags |= 0x8c9;
        y = self->y + self->height * 8 - 22;
        state = i == self->pressed ? 2 : (i == self->selected ? 1 : 0);
        func_0202165c(h, 3, x);
        func_0202165c(h, 4, y);
        func_0202165c(h, 0x11, 1);
        func_0202165c(h, 0x12, 0);
        func_0202165c(h, 0xd, state);
        func_0202165c(h, 0, flags);
    }
    return 1;
}
