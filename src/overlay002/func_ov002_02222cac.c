typedef unsigned short u16;
struct Event {
    u16 id;
    u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
    u16 pad:6; u16 value:9; u16 rest4:1;
};
struct Card { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned value:8; unsigned rest:2; char tail[16]; };
struct Player { char pad[48]; struct Card cards[5]; char tail[2004]; };
struct Arg;
typedef struct { u16 f_0; u16 f_2; } Self02210104;
struct Obj1074c;
struct Self0;
struct Self;
struct Self02221fc0;
struct F0222623c_Self;
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021de910(int a, int b, int c);
extern int func_ov002_0220e75c(void *self, int unused1);
extern int func_ov002_02210104(Self02210104 *self, int unused1);
extern int func_ov002_0221074c(struct Obj1074c *self, int unused1);
/* This caller forwards two arguments to the four-parameter definition. */
extern int func_ov002_0221a798();
extern int func_ov002_0221b6d4(struct Self0 *self);
extern int func_ov002_02220340(struct Self *self);
/* Case 0x1694 forwards r1, unused by the one-argument C definition. */
extern int func_ov002_02221fc0(struct Self02221fc0 *self, int unused1);
extern int func_ov002_0222623c(struct F0222623c_Self *self);
int func_ov002_02222cac(struct Event *self, int arg) {
    if (self->mode == 1 && self->category == 5) {
        int side = self->owner;
        int slot = self->slot;
        struct Card *card = &data_ov002_022cf16c[side & 1].cards[slot];
        if (self->value != card->value * 2 + card->flag) return 0;
        func_ov002_021de910((int)self, side, slot);
        return 0;
    }
    switch (self->id) {
    case 0x14fd: return func_ov002_0221a798((struct Arg *)self, arg);
    case 0x14ff: return func_ov002_0221b6d4((struct Self0 *)self);
    case 0x1501: return func_ov002_0221074c((struct Obj1074c *)self, arg);
    case 0x1502: return func_ov002_0221b6d4((struct Self0 *)self);
    case 0x1503: return func_ov002_02220340((struct Self *)self);
    case 0x1504: return func_ov002_0222623c((struct F0222623c_Self *)self);
    case 0x1506: return func_ov002_02210104((Self02210104 *)self, arg);
    case 0x1526: return func_ov002_0220e75c(self, arg);
    case 0x1694: return func_ov002_02221fc0((struct Self02221fc0 *)self, arg);
    }
    return 0;
}
