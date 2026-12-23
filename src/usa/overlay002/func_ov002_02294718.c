typedef unsigned short u16;
struct Self {
    u16 id;
    u16 owner:1; u16 rest2:15;
    u16 pad4:6; u16 index:9; u16 rest4:1;
};
struct Card { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Player { char pad0[12]; unsigned count; char pad10[272]; struct Card cards[466]; };
struct Count { unsigned count; char pad[2148]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern int func_ov002_0227c588(int player, int level, int id);
extern int func_0202b95c(int id);
extern int func_ov002_02281494(int id, int flag);
int func_ov002_02294718(struct Self *self) {
    unsigned int i;
    unsigned int cnt;
    unsigned int b;
    int count = 0;
    b = self->owner;
    cnt = data_ov002_022cf098[b & 1].count;
    if (cnt <= 3) return 0;
    i = 0;
    if (i < cnt) {
        do {
            struct Card *card = &data_ov002_022cf08c[b & 1].cards[i];
            if (self->index != card->index * 2 + card->side) {
                int id = card->id;
                if (func_ov002_0227c588(b, 1, id & 0xffff) == 0) {
                    int level = func_0202b95c(id);
                    if (level >= 3 && func_ov002_02281494(id, 0) == 0)
                        count++;
                }
            }
            i++;
            b = self->owner;
        } while (i < data_ov002_022cf08c[b & 1].count);
    }
    return count >= 2;
}
