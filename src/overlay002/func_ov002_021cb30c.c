typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { Card card; char pad[0x10]; } Entry;
typedef struct { u16 a,b,c; char pad[0x806]; int active,state; } State;
extern State data_ov002_022ce950;
typedef struct { char pad[0x30]; Entry cards[12]; char tail[0x748]; } Player;
typedef struct { u16 value; char pad[0x12]; } Flag;
typedef struct { Flag slots[12]; char tail[0x778]; } Flags;
extern Player data_ov002_022cf16c[];
extern Flags data_ov002_022cf1a2[], data_ov002_022cf1a4[];
extern Entry data_ov002_022cd4b8[];
extern int data_ov002_022cd3f4;
typedef struct { int value; char pad[0x34]; } Status;
extern Status data_ov002_022cd454[];
typedef struct { char pad[0xd4]; u32 flags; } Duel;
extern Duel data_ov002_022d016c;
extern void func_ov002_021b1e80(int a0,int a1);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
extern int func_ov002_0229cd70(int a,int b,int c);
/* This caller supplies only the first two arguments of the four-argument thunk. */
extern int func_ov002_0229cd5c();
void func_ov002_021cb30c(void) {
    int player = (data_ov002_022ce950.a & 0x8000) ? 1 : 0;
    int index = data_ov002_022ce950.b;
    int dest = data_ov002_022ce950.c;
    Loc from,to;
    switch(data_ov002_022ce950.state) {
    case 0:
        from.player = (u16)player;
        from.kind = 0;
        from.index = (u16)index;
        from.b15 = data_ov002_022cf1a2[player & 1].slots[index].value;
        from.b14 = data_ov002_022cf1a4[player & 1].slots[index].value;
        to.player = (u16)player;
        to.kind = (u16)index;
        to.index = 0xff;
        to.b15 = from.b15;
        to.b14 = from.b14;
        func_ov002_0229ade0(0x18,(u16)(data_ov002_022cf16c[player & 1].cards[index].card.hi*2+data_ov002_022cf16c[player & 1].cards[index].card.flag13)|0x60000,*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce950.state++;
        break;
    case 1:
        func_ov002_021b1e80(player,index);
        func_ov002_0229cd70((int)&data_ov002_022cd4b8[dest],(int)&data_ov002_022cf16c[player & 1].cards[index],0x14);
        data_ov002_022cd4b8[dest].card.b21 = data_ov002_022cd454[data_ov002_022cd3f4 ^ dest].value > 0 ? 1:0;
        func_ov002_0229cd5c((int)&data_ov002_022cf16c[player & 1].cards[index],0x14);
        data_ov002_022d016c.flags &= ~(1 << (index + (player << 4)));
        data_ov002_022ce950.active = 0;
        break;
    }
}
