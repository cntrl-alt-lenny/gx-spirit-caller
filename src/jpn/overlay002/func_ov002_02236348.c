typedef unsigned short u16;
struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct state { char pad[0x5a8]; int state; };
struct slot { unsigned int id:13; unsigned int rest:19; };
extern struct state data_ov002_022ce1a8;
struct row { struct slot card; char pad[16]; };
struct player { char pad[0x30]; struct row rows[11]; char tail[0x75c]; };
extern struct player data_ov002_022cf08c[];
extern int func_0202b95c(int id);
extern int func_0202e274(int unused0);
extern int func_0202e2a4(int unused0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bbcc8(int a, int b);
/* Original call supplies only two arguments to the four-parameter thunk. */
extern int func_ov002_021d8198();
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_0220e428(void *self);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223f5dc(struct node *self);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
int func_ov002_02236348(struct node *self) {
    switch (data_ov002_022ce1a8.state) {
    case 128: {
        int val, hi; unsigned char lo;
        if (func_ov002_0220e428(self) == 0) return 0;
        val = func_ov002_0223dda4(self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;
        self->card = data_ov002_022cf08c[lo & 1].rows[hi].card.id;
        if (func_0202e274(self->card) != 0) return 0;
        if (func_0202e2a4(self->card) != 0) return 0;
        return 127;
    }
    case 127: {
        int val = func_ov002_0223f5dc(self);
        if (func_ov002_022535a4(self->side, self->id, val) == 0) {
            func_ov002_021ae320(self->side, 0x15);
            return 120;
        } else {
            func_ov002_021ae320(self->side, 0x33);
            return 126;
        }
    }
    case 126: {
        int val = func_ov002_0223f5dc(self);
        func_ov002_021af8f0(self->side, 6, self->id, val);
        return 125;
    }
    case 125: {
        int *val = func_ov002_021afa94();
        func_ov002_021d8198(self->side, (int)val);
        return 100;
    }
    case 120: {
        int count = func_ov002_021bbcc8(self->side, self->card);
        if (count < func_0202b95c(self->card)) func_ov002_0226af64(1 - self->side);
        return 100;
    }
    case 100:
        func_ov002_021e277c(self->side);
        return 0;
    default: return 0;
    }
}







