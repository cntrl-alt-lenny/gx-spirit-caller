typedef unsigned short u16;
typedef unsigned int u32;
struct Card { u32 id:13; u32 side:1; u32 rest:8; u32 index:8; u32 tail:2; };
struct Entry { struct Card card; u16 serial; u16 zero; u16 value; u16 pad; int flags; int tail; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
struct State { char pad[0xce8]; int serial; };
struct Count { u16 bits; u16 pad; };
extern struct Player data_ov002_022cf16c[];
extern struct State data_ov002_022d016c;
extern struct Count data_ov002_022d0250[];
/* no parameter list: the original sets only r0 and r1 here, the definition takes four */
extern int func_ov002_0229cd5c();
extern void func_ov002_021b91c4(int *dst, const int *src);
extern void func_ov002_021c9b80(int arg0, int arg1, int arg2, int arg3);

void func_ov002_021b9368(int player, int slot, struct Card *card, int value) {
    struct Entry *entry = &data_ov002_022cf16c[player & 1].cards[slot];
    struct Count *counter;
    int key;
    u16 bits;
    u16 count;

    func_ov002_0229cd5c((int)entry, 20);
    func_ov002_021b91c4((int *)&entry->card, (const int *)card);
    entry->serial = ++data_ov002_022d016c.serial;
    entry->zero = 0;
    entry->value = value;
    key = card->side;
    key = (card->index << 1) + key;
    counter = &data_ov002_022d0250[key];
    bits = counter->bits;
    count = ((u32)bits << 17 >> 30) + 1;
    counter->bits = (bits & ~0x6000) | ((u32)count << 30 >> 17);
    entry->flags = 0;
    func_ov002_021c9b80(player, slot, 0, player != card->side);
    func_ov002_021c9b80(player, slot, 20, value == 0);
    func_ov002_021c9b80(player, slot, 8, value);
}
