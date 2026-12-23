typedef struct { unsigned card:13; unsigned flag:1; unsigned pad:8; unsigned count:8; unsigned rest:2; } Card;
typedef struct { unsigned packed; unsigned pad; unsigned short value; char pad2[6]; unsigned flags; } Slot;
typedef struct { char pad[0x30]; Slot slots[5]; char tail[0x7d4]; } Bank;
typedef struct { char pad[0xd28]; unsigned index; } State;
extern char data_ov002_022cf08c[];
extern State data_ov002_022d008c;
extern int func_ov002_021b9dec(int player, int slot);
extern int func_0202e274(int unused0);
extern int func_0202ecb0(int id);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02263b7c(int self, int arg) {
    unsigned i;
    for (i = data_ov002_022d008c.index; i < 10; i = ++data_ov002_022d008c.index) {
        int player;
        unsigned slot = i % 5;
        player = self ^ (i / 5);
        unsigned card;
        Bank *base = (Bank *)((player & 1) * 0x868 + (int)data_ov002_022cf08c);
        unsigned offset = slot * 20;
        char *p = (char *)base + 0x30;
        card = ((Card *)(p + offset))->card;
        int id = func_ov002_021b9dec(player, slot);
        if (func_0202e274(card) && func_0202ecb0(id)) {
            unsigned flags = *(unsigned *)((char *)base + offset + 0x40);
            unsigned value = *(unsigned short *)((char *)base + offset + 0x38);
            value &= ~((flags >> 6) & 1);
            if (value & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                unsigned field;
                unsigned sign;
                Card *w = (Card *)(p + offset);
                unsigned short param;
                sign = player << 31;
                field = slot << 16;
                unsigned packed;
                sign &= 0x80000000;
                sign |= 0xa200000;
                field &= 0x1f0000;
                packed = (unsigned short)id | (sign | field);
                param = w->count * 2 + w->flag;
                if (func_ov002_021e2fc4(packed, (unsigned short)param, arg)) {
                    ++data_ov002_022d008c.index;
                    return 0;
                }
            }
        }
    }
    return 1;
}











