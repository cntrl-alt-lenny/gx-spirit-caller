typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 player:1; u16 kind:5; u16 index:10; } Input;
typedef struct Rec { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a; Input src,dst; u16 flags; char pad[0x804]; int active,state; int unused; Card card; } State;
extern State data_ov002_022ce870;
extern char data_ov002_022cf0a0[],data_ov002_022cf0a8[],data_ov002_022cf098[];
extern Card data_ov002_022cf088;
extern int data_ov002_022cd65c[];
extern int func_0202e1e0(int x);
/* Existing definition types self as void *, but this caller passes integer IDs. */
extern void func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern u32 func_ov002_021b939c(int id);
extern int func_ov002_021b98d4(int player,int id);
extern int func_ov002_021b9950(u32 a,u32 b);
extern void func_ov002_021ba924(int player,int kind,int extra);
extern void func_ov002_021baa58(int arg0,int kind,int v,struct Rec *p);
extern void func_ov002_021c2854(int player,int arg1,int arg2);
extern void func_ov002_021c28dc(int player,int arg);
extern void func_ov002_021c2b74(int player,u16 id);
extern void func_ov002_021c2c54(int player,u16 id);
extern void *func_ov002_021c9310(int player,int kind,int extra);
extern int func_ov002_021c9718(int player,int kind,int extra);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int func_ov002_0229acd0(int a,int b,int c,int d);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021cc178(void) {
    Input src = data_ov002_022ce870.src;
    int player = src.player;
    int kind = src.kind;
    int id = src.index;
    u32 found = func_ov002_021b939c(id);
    Input dst = data_ov002_022ce870.dst;
    int index = (u16)(found >> 16);
    int dp = dst.player;
    int dk = dst.kind;
    int di = dst.index;
    u16 flags = data_ov002_022ce870.flags;
    int lo = flags & 0xff;
    int hi = (flags >> 8) & 0xff;
    Loc from, to;
    Card *card;
    switch(data_ov002_022ce870.state) {
    case 0:
        if(kind == 14) {
            if(*(u32 *)(data_ov002_022cf0a0 + (player & 1)*0x868)-1 != func_ov002_021b98d4(player,id)) {
                func_ov002_021c2b74(player,(u16)id);
                func_ov002_0229acd0(0x16,player,kind,id);
            }
        }
        if(kind == 15) {
            if(*(u32 *)(data_ov002_022cf0a8 + (player & 1)*0x868)-1 != func_ov002_021b9950(player,id)) {
                func_ov002_021c2c54(player,(u16)id);
                func_ov002_0229acd0(0x16,player,kind,id);
            }
        }
        data_ov002_022ce870.state++;
        break;
    case 1:
        if(func_ov002_0229c6e8(0x16)) return;
        card = func_ov002_021c9310(player,kind,index);
        card->b18 = 0;
        card->b19 = 0;
        card->b17 = 0;
        card->b20 = 0;
        card->b21 = 0;
        func_ov002_021b90e4((int *)&data_ov002_022cf088,(const int *)card);
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.index = (u16)index;
        from.b15 = (u16)func_ov002_021c9718(from.player,from.kind,from.index);
        from.b14 = (u16)func_ov002_021c97ac(from.player,from.kind,from.index);
        to.player = (u16)dp;
        to.kind = (u16)(dk + di);
        to.index = 0;
        to.b15 = (u16)hi;
        to.b14 = (u16)lo;
        func_ov002_021ba924(from.player,from.kind,from.index);
        func_ov002_021baa58(to.player,to.kind,(u16)((unsigned char)lo | ((unsigned char)hi << 8)),&data_ov002_022cf088);
        func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.hi*2+data_ov002_022ce870.card.flag13),*(u16 *)&from,*(u16 *)&to);
        if(dp == data_ov002_022cd65c[1] && lo == 0 && dk >= 5 && dk <= 10) func_ov002_021b0b24(0x1d,1);
        data_ov002_022ce870.state++;
        break;
    case 2:
        data_ov002_022ce870.active = 0;
        break;
    }
}

