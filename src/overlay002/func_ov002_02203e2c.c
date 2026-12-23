typedef unsigned short u16;
struct node {
    u16 kind;
    u16 owner:1; u16 slot:5; u16 rest:10;
    u16 low:6; u16 serial:9; u16 top:1;
};
struct Entry {
    unsigned id:13; unsigned lowbit:1; unsigned mid:8; unsigned uid:8; unsigned top:2;
    char pad[16];
};
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021b3618(int player, int idx);

static inline int CardSerial(struct Entry *p) {
    return p->uid * 2 + p->lowbit;
}

int func_ov002_02203e2c(struct node *self) {
    if (self->serial != CardSerial(&data_ov002_022cf16c[self->owner & 1].cards[self->slot]))
        return 0;
    return func_ov002_021b3618(self->owner, self->slot) != 0xffff;
}
