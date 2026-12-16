typedef unsigned short u16;
typedef unsigned int u32;
struct Card {
    u16 id;
    u16 player:1, slot:5, kind:6, mode:2, flag:1, unused:1;
    u16 low:1, blocked:1, check:1, unused3:2, allowed:1, value:9, high:1;
};
struct Entry { u32 id:13, bit:1, pad2:8, value:8, pad3:2; u32 rest[4]; };
struct Player { char pad[0x30]; struct Entry entries[5]; char rest[0x7d4]; };
extern struct Player data_ov002_022cf16c[];
extern unsigned int func_0202b8c0(int id);
/* This caller forwards the card in r0. The callee is currently defined with (void). */
extern int func_ov002_02257d94(struct Card *card);
int func_ov002_021fd928(struct Card *card)
{
    int type;
    if (card->blocked) return 0;
    if (card->allowed) return 1;
    if (!func_ov002_02257d94(card)) return 0;
    if (card->check) {
        type = func_0202b8c0(card->id);
        switch (type) { case 2: case 3:
            if (card->mode != 0 && card->id != 0x1909) return 0;
        break; default:
            switch ((int)card->id) {
            case 0xfee: case 0x1103: case 0x1231: case 0x1238:
            case 0x1243: case 0x13eb: case 0x13f0: case 0x1432:
            case 0x14b2: case 0x1514: case 0x166c: case 0x16a2:
            case 0x173f: case 0x17f6: case 0x180f: case 0x184b:
            case 0x18d3:
                if (card->mode != 0) return 0;
                break;
            default: return 0;
            }
        }
    }
    type = func_0202b8c0(card->id);
    switch (type) { case 2: case 3: case 4:
        switch ((int)card->id) {
        case 0x1232: case 0x146f: case 0x150d: case 0x15ee: case 0x17af: case 0x19d8:
            break;
        default:
            if (card->mode != 2) {
                if (card->value != data_ov002_022cf16c[card->player & 1].entries[card->slot].value * 2 + data_ov002_022cf16c[card->player & 1].entries[card->slot].bit) return 0;
            }
            break;
        }
    }
    return 1;
}