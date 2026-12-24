typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 player:1; u16 kind:5; u16 index:8; u16 b14:1; u16 b15:1; } Loc;
typedef struct { u16 player:1; u16 kind:5; u16 index:10; } Input;
typedef struct Rec { u32 id:13; u32 flag13:1; u32 b14:1; u32 mode:2; u32 b17:1; u32 b18:1; u32 b19:1; u32 b20:1; u32 b21:1; u32 hi:8; u32 top:2; } Card;
typedef struct { u16 a; Input src,dst; u16 flags; char pad[0x804]; int active,state; int unused; Card card; } State;
extern State data_ov002_022ce950;
extern char data_ov002_022cf180[],data_ov002_022cf188[],data_ov002_022cf178[];
extern Card data_ov002_022cf168;
extern int data_ov002_022cd73c[];
extern int Card_IsMonster(int x);
/* Existing definition types self as void *, but this caller passes integer IDs. */
extern void func_ov002_021b0c04(int self,int arg1);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern u32 Ov002_FindCard(int id);
extern int Ov002_FindInGrave(int player,int id);
extern int Ov002_FindInRemoved(u32 a,u32 b);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_PlaceCardAt(int arg0,int kind,int v,struct Rec *p);
extern void Ov002_AddToActiveCardCounters(int player,int arg1,int arg2);
extern void Ov002_SetActiveCardFlag5(int player,int arg);
extern void Ov002_MoveGraveCopyToEnd(int player,u16 id);
extern void Ov002_MoveRemovedCopyToEnd(int player,u16 id);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetBattlePositionAt(int player,int kind,int extra);
extern int func_ov002_021c988c(int player,int kind,int extra);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandMoveCopyToSlot(void) {
    Input src = data_ov002_022ce950.src;
    int player = src.player;
    int kind = src.kind;
    int id = src.index;
    u32 found = Ov002_FindCard(id);
    Input dst = data_ov002_022ce950.dst;
    int index = (u16)(found >> 16);
    int dp = dst.player;
    int dk = dst.kind;
    int di = dst.index;
    u16 flags = data_ov002_022ce950.flags;
    int lo = flags & 0xff;
    int hi = (flags >> 8) & 0xff;
    Loc from, to;
    Card *card;
    switch(data_ov002_022ce950.state) {
    case 0:
        if(kind == 14) {
            if(*(u32 *)(data_ov002_022cf180 + (player & 1)*0x868)-1 != Ov002_FindInGrave(player,id)) {
                Ov002_MoveGraveCopyToEnd(player,(u16)id);
                func_ov002_0229ade0(0x16,player,kind,id);
            }
        }
        if(kind == 15) {
            if(*(u32 *)(data_ov002_022cf188 + (player & 1)*0x868)-1 != Ov002_FindInRemoved(player,id)) {
                Ov002_MoveRemovedCopyToEnd(player,(u16)id);
                func_ov002_0229ade0(0x16,player,kind,id);
            }
        }
        data_ov002_022ce950.state++;
        break;
    case 1:
        if(Ov002_IsScreenCommandBusy(0x16)) return;
        card = Ov002_GetCardWord(player,kind,index);
        card->b18 = 0;
        card->b19 = 0;
        card->b17 = 0;
        card->b20 = 0;
        card->b21 = 0;
        Ov002_CopyCardWord((int *)&data_ov002_022cf168,(const int *)card);
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.index = (u16)index;
        from.b15 = (u16)Ov002_GetBattlePositionAt(from.player,from.kind,from.index);
        from.b14 = (u16)func_ov002_021c988c(from.player,from.kind,from.index);
        to.player = (u16)dp;
        to.kind = (u16)(dk + di);
        to.index = 0;
        to.b15 = (u16)hi;
        to.b14 = (u16)lo;
        Ov002_RemoveCardAt(from.player,from.kind,from.index);
        Ov002_PlaceCardAt(to.player,to.kind,(u16)((unsigned char)lo | ((unsigned char)hi << 8)),&data_ov002_022cf168);
        func_ov002_0229ade0(0x18,(u16)(data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.flag13),*(u16 *)&from,*(u16 *)&to);
        if(dp == data_ov002_022cd73c[1] && lo == 0 && dk >= 5 && dk <= 10) func_ov002_021b0c04(0x1d,1);
        data_ov002_022ce950.state++;
        break;
    case 2:
        data_ov002_022ce950.active = 0;
        break;
    }
}

