typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 player:1; u16 kind:5; u16 index:10; } Input;
typedef struct Rec { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a; Input src,dst; u16 flags; char pad[0x804]; int active,state; int unused; Card card; } State;
typedef struct { int value; char pad[0x864]; } Player;
extern State data_ov002_022ce870;
extern Player data_ov002_022cf098[],data_ov002_022cf09c[],data_ov002_022cf0a0[],data_ov002_022cf0a4[],data_ov002_022cf0a8[],data_ov002_022cf1a8[];
extern Card data_ov002_022cf088;
extern int data_ov002_022cd65c[];
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_0202e2a4(int unused0);
extern int func_ov002_021b0b24(int self,int arg1);
extern void func_ov002_021b1e40(int a0,int a1,int a2,int a3,int a4);
extern void func_ov002_021b90e4(int *dst,const int *src);
extern void func_ov002_021ba924(int player,int kind,int extra);
extern void func_ov002_021baa58(int arg0,int kind,int v,struct Rec *p);
extern void func_ov002_021c2854(int player,int arg1,int arg2);
extern void func_ov002_021c28dc(int player,int arg);
extern void *func_ov002_021c9310(int player,int kind,int extra);
extern int func_ov002_021c9718(int player,int kind,int extra);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern void func_ov002_021c9a4c(int arg0,int arg1,int arg2);
extern int func_ov002_0229acd0(int a,int b,int c,int d);

void func_ov002_021cba94(void) {
    Input src, dst;
    int player;
    int index;
    int dp;
    int dk;
    int di;
    int flags;
    Card *card;
    int kind;
    int mode;
    Loc from, to;

    src = data_ov002_022ce870.src;
    player = src.player;
    kind = src.kind;
    index = src.index;
    dst = data_ov002_022ce870.dst;
    dp = dst.player;
    dk = dst.kind;
    di = dst.index;
    flags = data_ov002_022ce870.flags;
    mode = (((flags & 0x20)?1:0)<<1) | ((flags & 0x10)?1:0);
    if (kind + index <= 10) { kind += index; index = 0; }
    switch (data_ov002_022ce870.state) {
    case 0:
        card = func_ov002_021c9310(player,kind,index);
        card->b18 = (flags & 1) ? 1 : 0;
        card->b19 = 0;
        card->b17 = 0;
        card->b20 = 0;
        card->mode = mode;
        if (dk == 14 && !func_0202e2a4(card->id)) {
            if (kind < 5 && !(flags & 8) && func_0202e1e0(card->id)) {
                if (player == dp) data_ov002_022cf1a8[player & 1].value |= 0x2000000;
                if ((int)func_0202b854(card->id) >= 8) func_ov002_021b1e40(player,11,1,0x165a,0);
                func_ov002_021c2854(0,0x14bf,1 << (card->flag13 << 3));
                func_ov002_021c2854(1,0x14bf,1 << (card->flag13 << 3));
            }
            func_ov002_021c2854(0,0x1361,1 << (card->flag13 << 3));
            func_ov002_021c2854(1,0x1361,1 << (card->flag13 << 3));
            if (func_0202e1e0(card->id)) func_ov002_021c28dc(1-card->flag13,0x1574);
        }
        switch (dk) {
        case 11: case 12: case 13: card->b14 = 0; card->mode = 0; card->b21 = 0; break;
        case 15: card->b21 = 0; break;
        }
        func_ov002_021b90e4((int *)&data_ov002_022cf088,(const int *)card);
        if (player == (data_ov002_022cd65c[1]^1) && (flags & 1)) {
            if (dk == 15 && !func_0202e2a4(card->id)) {
                func_ov002_021b0b24(0x26,1);
                if (func_0202e1e0(data_ov002_022ce870.card.id)) func_ov002_021b0b24(0x27,1);
            }
            if (dk == 11) func_ov002_021b0b24(0x2b,1);
            if (dk == 13) func_ov002_021b0b24(0x2c,1);
            if (kind <= 4 && (dk == 11 || dk == 13)) func_ov002_021b0b24(0x2a,1);
        }
        switch (dk) {
        case 13: if (di > 0) di = data_ov002_022cf09c[dp & 1].value; break;
        case 12: if (di > 0) di = data_ov002_022cf0a4[dp & 1].value; break;
        case 14: if (di > 0) di = data_ov002_022cf0a0[dp & 1].value; break;
        case 15: if (di > 0) di = data_ov002_022cf0a8[dp & 1].value; break;
        case 11: di = data_ov002_022cf098[dp & 1].value; func_ov002_021c9a4c(dp,2,1); break;
        }
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.index = (u16)index;
        from.b15 = (u16)func_ov002_021c9718(from.player,from.kind,from.index);
        from.b14 = (u16)func_ov002_021c97ac(from.player,from.kind,from.index);
        to.player = (u16)dp;
        to.kind = (u16)dk;
        to.index = (u16)di;
        func_ov002_021ba924(from.player,from.kind,from.index);
        {
            int v = dk == 15 ? 0 : to.index;
            if (flags & 0x2040) {
                if (flags & 0x2000) kind = 0xff;
                {
                    int lo = ((from.b15 << 2) | (from.b14 << 1)) | player;
                    unsigned char hi = kind & 15;
                    v = (u16)(0x40 | ((unsigned char)((lo & 15) | (hi << 4)) << 8));
                }
            }
            func_ov002_021baa58(to.player,to.kind,v,&data_ov002_022cf088);
        }
        to.b15 = (u16)func_ov002_021c9718(to.player,to.kind,to.index);
        to.b14 = (u16)func_ov002_021c97ac(to.player,to.kind,to.index);
        func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.hi*2+data_ov002_022ce870.card.flag13),*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce870.state++;
        break;
    case 1:
        data_ov002_022ce870.active = 0;
        break;
    }
}
