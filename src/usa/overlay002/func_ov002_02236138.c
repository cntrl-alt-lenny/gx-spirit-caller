typedef unsigned short u16;
struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct Node;
struct state { char pad[0x5a8]; int state; };
struct row { unsigned int id:13; unsigned int bit:1; unsigned int pad:8; unsigned int hi:8; unsigned int rest:2; };
extern struct state data_ov002_022ce1a8;
extern int func_0202b95c(int id);
extern int func_0202e274(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021bbcc8(int a, int b);
extern void func_ov002_021e1780(int arg0, int idx, int arg2);
extern int func_ov002_021e277c(int arg0);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_0223f5dc(struct node *self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226af64(int arg0);
int func_ov002_02236138(struct node *self) {
    switch (data_ov002_022ce1a8.state) {
    case 128: {
        int val, lo, hi;
        if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0) {
            val = func_ov002_0223dda4(self, 0);
            lo = val & 0xff;
            hi = (((u16)val) >> 8) & 0xff;
            if (func_ov002_02257564((int)self, lo, hi) != 0) {
                self->card = func_ov002_021b9dec(lo, hi);
                val = func_ov002_0223f5dc(self);
                if (func_ov002_022535a4(self->side, self->id, val) == 0) {
                    if (func_0202e274(self->card) != 0) return 0;
                    func_ov002_021ae320(self->side, 0xd);
                    return 120;
                } else {
                    func_ov002_021ae320(self->side, 0x3a);
                    return 126;
                }
            }
        }
        return 0;
    }
    case 126: {
        int val = func_ov002_0223f5dc(self);
        func_ov002_021af8f0(self->side, 6, self->id, val);
        return 125;
    }
    case 125: {
        struct row *p = (struct row *)func_ov002_021afa94();
        struct row *q = (struct row *)func_ov002_021afa94();
        func_ov002_021e1780(self->side, q->hi * 2 + p->bit, 0);
        return 100;
    }
    case 120: {
        int count = func_ov002_021bbcc8(self->side, self->card);
        if (count < func_0202b95c(self->card)) func_ov002_0226af64(1 - self->side);
        return 100;
    }
    case 100:
        if (func_0202e274(self->card) == 0) func_ov002_021e277c(self->side);
        return 0;
    default: return 0;
    }
}
