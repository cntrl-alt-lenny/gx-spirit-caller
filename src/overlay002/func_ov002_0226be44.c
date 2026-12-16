typedef unsigned short u16;
struct Card { unsigned id:13; unsigned a:1; unsigned pad:8; unsigned f:8; unsigned rest:2; };
struct Player { char pad[0x120]; struct Card cards[5]; char tail[0x734]; };
struct State { char pad[0xd94]; int fd94; };
struct Misc { char pad[0xa2]; u16 fa2; char pad2[0x10]; u16 fb4; };
extern struct Player data_ov002_022cf16c[];
extern struct State data_ov002_022d016c;
extern struct Misc data_ov002_022d0e6c;
extern int func_ov002_022536e8(int player, int arg1, int arg2);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern int func_0202df78(int a, int b);
extern int func_0202e234(int x);
int func_ov002_0226be44(int player, int kind, int slot) {
    int offset;
    int r;
    unsigned id;
    struct Card *cards;
    if (player == data_ov002_022d016c.fd94 && kind == 0xb) {
        offset = (player & 1) * 0x868;
        cards = (struct Card *)(offset + (unsigned)data_ov002_022cf16c + 0x120);
        id = cards[slot].id;
        r = 1;
        switch (data_ov002_022d0e6c.fb4) {
        case 0x135b:
        case 0x137c:
        case 0x1579:
        case 0x17c3:
            r = func_ov002_022536e8(player, data_ov002_022d0e6c.fb4, slot);
            break;
        case 0x16d3:
            r = func_0202df78(id, data_ov002_022d0e6c.fa2);
            break;
        case 0x15dc:
        case 0x1888:
            r = func_ov002_021b3fd8(player, 0xb, 0x12a1, cards[slot].f * 2 + cards[slot].a) == 0;
            break;
        case 0x1a19:
            r = func_0202e234(id);
            break;
        }
        if (r != 0) return 0x800;
    }
    return 0;
}
