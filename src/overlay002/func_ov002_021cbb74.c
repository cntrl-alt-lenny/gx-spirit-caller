typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 player:1; u16 kind:5; u16 index:10; } Input;
typedef struct Rec { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a; Input src,dst; u16 flags; char pad[0x804]; int active,state; int unused; Card card; } State;
typedef struct { int value; char pad[0x864]; } Player;
extern State data_ov002_022ce950;
extern Player data_ov002_022cf178[],data_ov002_022cf17c[],data_ov002_022cf180[],data_ov002_022cf184[],data_ov002_022cf188[],data_ov002_022cf288[];
extern Card data_ov002_022cf168;
extern int data_ov002_022cd73c[];
extern unsigned int func_0202b8a8(int id);
extern int func_0202e234(int x);
extern int func_0202e2f8(int unused0);
extern int func_ov002_021b0c04(int self,int arg1);
extern void func_ov002_021b1f20(int a0,int a1,int a2,int a3,int a4);
extern void func_ov002_021b91c4(int *dst,const int *src);
extern void func_ov002_021baa04(int player,int kind,int extra);
extern void func_ov002_021bab38(int arg0,int kind,int v,struct Rec *p);
extern void func_ov002_021c2934(int player,int arg1,int arg2);
extern void func_ov002_021c29bc(int player,int arg);
extern void *func_ov002_021c93f0(int player,int kind,int extra);
extern int func_ov002_021c97f8(int player,int kind,int extra);
extern int func_ov002_021c988c(int player,int kind,int extra);
extern void func_ov002_021c9b2c(int arg0,int arg1,int arg2);
extern int func_ov002_0229ade0(int a,int b,int c,int d);

void func_ov002_021cbb74(void) {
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

    src = data_ov002_022ce950.src;
    player = src.player;
    kind = src.kind;
    index = src.index;
    dst = data_ov002_022ce950.dst;
    dp = dst.player;
    dk = dst.kind;
    di = dst.index;
    flags = data_ov002_022ce950.flags;
    mode = (((flags & 0x20)?1:0)<<1) | ((flags & 0x10)?1:0);
    if (kind + index <= 10) { kind += index; index = 0; }
    switch (data_ov002_022ce950.state) {
    case 0:
        card = func_ov002_021c93f0(player,kind,index);
        card->b18 = (flags & 1) ? 1 : 0;
        card->b19 = 0;
        card->b17 = 0;
        card->b20 = 0;
        card->mode = mode;
        if (dk == 14 && !func_0202e2f8(card->id)) {
            if (kind < 5 && !(flags & 8) && func_0202e234(card->id)) {
                if (player == dp) data_ov002_022cf288[player & 1].value |= 0x2000000;
                if ((int)func_0202b8a8(card->id) >= 8) func_ov002_021b1f20(player,11,1,0x165a,0);
                func_ov002_021c2934(0,0x14bf,1 << (card->flag13 << 3));
                func_ov002_021c2934(1,0x14bf,1 << (card->flag13 << 3));
            }
            func_ov002_021c2934(0,0x1361,1 << (card->flag13 << 3));
            func_ov002_021c2934(1,0x1361,1 << (card->flag13 << 3));
            if (func_0202e234(card->id)) func_ov002_021c29bc(1-card->flag13,0x1574);
        }
        switch (dk) {
        case 11: case 12: case 13: card->b14 = 0; card->mode = 0; card->b21 = 0; break;
        case 15: card->b21 = 0; break;
        }
        func_ov002_021b91c4((int *)&data_ov002_022cf168,(const int *)card);
        if (player == (data_ov002_022cd73c[1]^1) && (flags & 1)) {
            if (dk == 15 && !func_0202e2f8(card->id)) {
                func_ov002_021b0c04(0x26,1);
                if (func_0202e234(data_ov002_022ce950.card.id)) func_ov002_021b0c04(0x27,1);
            }
            if (dk == 11) func_ov002_021b0c04(0x2b,1);
            if (dk == 13) func_ov002_021b0c04(0x2c,1);
            if (kind <= 4 && (dk == 11 || dk == 13)) func_ov002_021b0c04(0x2a,1);
        }
        switch (dk) {
        case 13: if (di > 0) di = data_ov002_022cf17c[dp & 1].value; break;
        case 12: if (di > 0) di = data_ov002_022cf184[dp & 1].value; break;
        case 14: if (di > 0) di = data_ov002_022cf180[dp & 1].value; break;
        case 15: if (di > 0) di = data_ov002_022cf188[dp & 1].value; break;
        case 11: di = data_ov002_022cf178[dp & 1].value; func_ov002_021c9b2c(dp,2,1); break;
        }
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.index = (u16)index;
        from.b15 = (u16)func_ov002_021c97f8(from.player,from.kind,from.index);
        from.b14 = (u16)func_ov002_021c988c(from.player,from.kind,from.index);
        to.player = (u16)dp;
        to.kind = (u16)dk;
        to.index = (u16)di;
        func_ov002_021baa04(from.player,from.kind,from.index);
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
            func_ov002_021bab38(to.player,to.kind,v,&data_ov002_022cf168);
        }
        to.b15 = (u16)func_ov002_021c97f8(to.player,to.kind,to.index);
        to.b14 = (u16)func_ov002_021c988c(to.player,to.kind,to.index);
        func_ov002_0229ade0(0x18,(u16)(data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.flag13),*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce950.state++;
        break;
    case 1:
        data_ov002_022ce950.active = 0;
        break;
    }
}
