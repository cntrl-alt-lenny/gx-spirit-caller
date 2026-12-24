typedef unsigned short u16;
typedef struct Rec { unsigned int id:13; unsigned int flag13:1; unsigned int b14:3; unsigned int b17:1; unsigned int b18:1; unsigned int b19:1; unsigned int b20:1; unsigned int b21:1; unsigned int hi:8; unsigned int pad:2; } Rec;
typedef struct { u16 player:1; u16 kind:5; u16 extra:8; u16 flag14:1; u16 flag15:1; } Packed;
typedef struct { u16 flags, kind, dest, id; char pad[0x804]; int active, state, timer; Rec card; } State;
extern State data_ov002_022ce950;
extern int data_ov002_022cd73c[];
extern Rec data_ov002_022cf168;
extern char data_ov002_022cf288[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int x);
extern int Card_IsToken(int x);
extern void func_ov002_021b0c04(int self, int arg1);
extern void func_ov002_021b1f20(int a0,int a1,int a2,int a3,int a4);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern unsigned int Ov002_FindCard(int id);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_PlaceCardAt(int arg0,int kind,int v,struct Rec *p);
extern void Ov002_AddToActiveCardCounters(int player,int arg1,int arg2);
extern void Ov002_SetActiveCardFlag5(int player,int arg);
extern void *Ov002_GetCardWord(int player,int kind,int extra);
extern int Ov002_GetBattlePositionAt(int player,int kind,int extra);
extern int func_ov002_021c988c(int player,int kind,int extra);
extern int func_ov002_0229ade0(int a,int b,int c,int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandTributeCard(void) {
    int player = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
    int kind = data_ov002_022ce950.kind;
    int dest = data_ov002_022ce950.dest;
    int id = data_ov002_022ce950.id;
    int extra = (u16)(Ov002_FindCard(id) >> 16);
    Rec *p;
    Packed from, to;
    switch (data_ov002_022ce950.state) {
    case 0:
        if (Ov002_IsScreenCommandBusy(0x2a) != 0) return;
        data_ov002_022ce950.state++;
        break;
    case 1:
        func_ov002_0229ade0(0x2a,player,kind,id);
        data_ov002_022ce950.state++;
        data_ov002_022ce950.timer = 0;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2a) != 0) return;
        data_ov002_022ce950.state++;
        break;
    case 3:
        p = Ov002_GetCardWord(player,kind,extra);
        p->b20 = 0;
        p->b17 = 0;
        p->b19 = 0;
        p->b18 = 0;
        if (dest == 15) p->b21 = 0;
        if (dest == 14 && Card_IsToken(p->id) == 0) {
            if (kind < 5 && dest == 14 && Card_IsMonster(p->id) != 0) {
                if (player == p->flag13) *(unsigned int *)(data_ov002_022cf288 + (player & 1) * 0x868) |= 0x2000000;
                if ((int)Card_GetLevel(p->id) >= 8) func_ov002_021b1f20(player,11,1,0x165a,0);
                Ov002_AddToActiveCardCounters(0,0x14bf,1 << (p->flag13 << 3));
                Ov002_AddToActiveCardCounters(1,0x14bf,1 << (p->flag13 << 3));
            }
            Ov002_AddToActiveCardCounters(0,0x1361,1 << (p->flag13 << 3));
            Ov002_AddToActiveCardCounters(1,0x1361,1 << (p->flag13 << 3));
            if (Card_IsMonster(p->id) != 0) Ov002_SetActiveCardFlag5(1-p->flag13,0x1574);
        }
        if (dest == 15 && Card_IsToken(p->id) == 0) {
            Ov002_AddToActiveCardCounters(0,0x16da,1);
            Ov002_AddToActiveCardCounters(1,0x16da,1);
        }
        if (player == data_ov002_022cd73c[1]) func_ov002_021b0c04(0x1e,1);
        Ov002_CopyCardWord((int *)&data_ov002_022cf168,(const int *)p);
        from.player = (u16)player;
        from.kind = (u16)kind;
        from.extra = (u16)extra;
        from.flag15 = (u16)Ov002_GetBattlePositionAt(from.player,from.kind,from.extra);
        from.flag14 = (u16)func_ov002_021c988c(from.player,from.kind,from.extra);
        to.player = (u16)data_ov002_022ce950.card.flag13;
        to.kind = (u16)dest;
        to.extra = (u16)(dest != 13);
        Ov002_RemoveCardAt(from.player,from.kind,from.extra);
        Ov002_PlaceCardAt(to.player,to.kind,dest == 15 ? 0 : to.extra,&data_ov002_022cf168);
        to.flag15 = (u16)Ov002_GetBattlePositionAt(to.player,to.kind,to.extra);
        to.flag14 = (u16)func_ov002_021c988c(to.player,to.kind,to.extra);
        func_ov002_0229ade0(0x18,0x80000 | (u16)(data_ov002_022ce950.card.hi * 2 + data_ov002_022ce950.card.flag13),*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce950.state++;
        break;
    default:
        data_ov002_022ce950.active = 0;
        break;
    }
}



