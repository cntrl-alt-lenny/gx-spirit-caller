typedef unsigned short u16;
typedef struct {
    u16 id;
    u16 side : 1;
    u16 pad2 : 15;
    u16 pad4 : 2;
    u16 blocked : 1;
    u16 pad5 : 13;
} S;
typedef struct { char pad[0x5a8]; int state; } State;
typedef struct { char pad[0xb0]; u16 id; } Global;
typedef struct { char pad[0x418]; int entries[0x114]; } Player;
extern State data_ov002_022ce1a8;
extern Global data_ov002_022d0d8c;
extern char data_ov002_022cf08c[];
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_0226b084(int arg0, int arg1, int arg2);
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_022202f4(S *p) {
    if (p->blocked) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022535a4(1 - p->side, p->id, 0) == 0) return 0;
        if (func_ov002_021bc538(1 - p->side) == 0) return 0;
        if (func_ov002_021ca1d8(1 - p->side) == 0) return 0;
        func_ov002_0226afa4(1 - p->side, p->id);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022d0d8c.id == 0) return 0;
        func_ov002_0226b084(1 - p->side, p->id, 0);
        return 0x7e;
    case 0x7e:
        {
            int idx;
            int side = 1 - p->side;
            idx = func_ov002_021b98d4(side, data_ov002_022d0d8c.id);
            idx = (int)data_ov002_022cf08c + (side & 1) * 0x868 + 0x418 + idx * 4;
            func_ov002_0227acc8(side, (void *)idx, 1, 0);
            return 0x7d;
        }
    }
    return 0;
}






