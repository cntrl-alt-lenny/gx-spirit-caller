typedef unsigned short u16;
struct Self {
    u16 id;
    u16 owner:1; u16 rest2:15;
    u16 pad4:6; u16 index:9; u16 rest4:1;
};
union Card {
    unsigned raw;
    struct { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; } fields;
};
struct Player { char pad0[12]; unsigned count; char pad10[272]; union Card cards[466]; };
struct Count { unsigned count; char pad[2148]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];
extern int func_ov002_0227c678(int player, int level, int id);
extern unsigned short func_0202b9b0(unsigned short key);
extern int func_ov002_022815a4(int id, int flag);
int func_ov002_02294828(struct Self *self) {
    unsigned int i;
    unsigned int cnt;
    unsigned int b;
    int count = 0;
    b = self->owner;
    cnt = data_ov002_022cf178[b & 1].count;
    if (cnt <= 3) return 0;
    i = 0;
    if (i < cnt) {
        do {
            union Card *card = &data_ov002_022cf16c[b & 1].cards[i];
            if (self->index != card->fields.index * 2 + card->fields.side) {
                u16 bits = card->raw << 3;
                u16 key = bits >> 3;
                int id = key;
                if (func_ov002_0227c678(b, 1, id & 0xffff) == 0) {
                    int level = func_0202b9b0(key);
                    if (level >= 3 && func_ov002_022815a4(id, 0) == 0)
                        count++;
                }
            }
            i++;
            b = self->owner;
        } while (i < data_ov002_022cf16c[b & 1].count);
    }
    return count >= 2;
}
