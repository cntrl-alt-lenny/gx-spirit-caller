typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u16 pair:16; u16 kind:4; u16 mode:4; u16 rest:8; u16 unused; u16 next; } Node;
typedef struct { u32 id:13; u32 rest:19; int words[4]; } Entry;
typedef struct { char pad[0x30]; Entry cards[11]; char tail[0x75c]; } Player;
typedef struct { int pad; int kind; int pad2; int flags; int pad3[5]; int inhibit; } Card;
typedef struct { int f0, field, f8; u32 flags; int f10[5]; int mask24, mask28; } Context;
extern Player data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1a6[];
extern char data_ov002_022cf1ac[];
extern Node data_ov002_022d0650[];
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021baca8(int a0, int a1, int a2);
extern u32 func_ov002_021c3e40(Card *card, int side, int index, int other, int slot);
extern u32 func_ov002_021c4158(Context *ctx, int player, int slot, int other, int target);
int func_ov002_021c7f48(void *ctx, int side, int slot, int other, int index) {
    int n = *(u16 *)(data_ov002_022cf1a6 + (side & 1)*0x868 + slot*20);
    while (n) {
        Node *p = &data_ov002_022d0650[n];
        int b;
        int pair = p->pair;
        int a = (u8)pair;
        b = (u8)((u16)pair >> 8);
        n = p->next;
        switch(p->kind) {
        case 10: case 11: case 12: case 13:
            if (other == a && index == b) return 1;
            break;
        case 6: case 7:
            if (other == a && index == b) {
                switch (func_ov002_021b9ecc(a,b)) {
                case 0x1280: case 0x128a: case 0x1743: return 4;
                case 0xff9: return 5;
                case 0x1a7c: if(p->mode) return 5; break;
                }
                if (func_0202b8c0(data_ov002_022cf16c[a & 1].cards[b].id) == 4) return 2;
                else return 6;
            }
            break;
        }
    }
    if (slot < 5 && *(u16 *)(data_ov002_022cf1a4 + (side & 1)*0x868 + slot*20)) {
        u32 f = *(u32 *)(data_ov002_022cf1ac + (other & 1)*0x868 + index*20);
        u32 h = *(u16 *)(data_ov002_022cf1a4 + (other & 1)*0x868 + index*20);
        if ((h & ~((f >> 6)&1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            if (index == 10) {
                if (func_ov002_021c3e40(ctx,other,index,side,slot)) return 3;
            } else {
                if (func_ov002_021c4158(ctx,other,index,side,slot)) return 5;
                if (func_ov002_021baca8(other,index,0x1905)) {
                    if (side != other || slot != index) return 5;
                }
            }
        }
    }
    return 0;
}
