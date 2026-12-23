typedef unsigned int u32;
typedef struct { u32 pad0:13; u32 flag:1; u32 pad1:8; u32 value:8; u32 pad2:2; } Card;
typedef struct { char pad[0x260]; Card cards[386]; } Side;
extern Side data_ov002_022cf08c[];
extern char data_ov002_022cf814[];
extern char data_ov002_022cf0c4[];
extern u32 data_ov002_022d008c[];
extern int data_ov002_022cd65c[];
extern int data_ov002_022cd314[];
extern unsigned short data_ov002_022cd3d8[];
extern unsigned short data_ov002_022cd3ec[];
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021c3be8(int a0);
int func_ov002_021c97ac(int player, int kind, int extra) {
    int sum;
    unsigned short *p;
    switch (kind) {
    case 12: return 0;
    case 13: {
        Card *c = &data_ov002_022cf08c[player & 1].cards[extra];
        return func_ov002_021b3ef8(player, 11, 0x12a1, c->value * 2 + c->flag) ^ ((data_ov002_022d008c[0x34] >> 2) & 1);
    }
    case 14: return 1;
    case 15: {
        int v = *(unsigned short *)(data_ov002_022cf814 + (player & 1) * 0x868 + extra * 2);
        switch (v & 0xff) {
        case 0x80: return 0;
        case 0x40: return ((v >> 8) & 0xff) >> 1 & 1;
        default: return 1;
        }
    }
    case 11:
        if (player == data_ov002_022cd65c[1] || func_ov002_021c3be8(player)) return 1;
        return 0;
    }
    sum = kind + extra;
    if (sum > 10) {
        if (player == data_ov002_022cd314[0] && kind == data_ov002_022cd314[7]) p = data_ov002_022cd3d8;
        else p = data_ov002_022cd3ec;
        return p[4];
    }
    return *(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + sum * 0x14);
}

