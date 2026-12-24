typedef unsigned short u16;
typedef struct Rec { unsigned int id:13; unsigned int flag13:1; unsigned int b14:3; unsigned int b17:1; unsigned int b18:1; unsigned int b19:1; unsigned int b20:1; unsigned int b21:1; unsigned int hi:8; unsigned int pad:2; unsigned int rest[3]; unsigned int low:25; unsigned int marker:1; unsigned int upper:6; } Rec;
typedef struct { u16 player:1; u16 kind:5; u16 extra:8; u16 flag14:1; u16 flag15:1; } Packed;
typedef struct { u16 flags, kind, dest, opt; char pad[0x804]; int active, state, timer; Rec card; } State;
typedef struct { int a,b; char pad[0x14]; int c,d; char pad2[0x34]; int e; char pad3[0x34]; int f; } Info;
extern State data_ov002_022ce950;
extern Info gOv002_Battle;
extern Rec gOv002_SavedBattleSlots, gOv002_SavedTargetSlot, data_ov002_022cf168;
extern char data_ov002_022cf288[], data_ov002_022cf282[], data_ov002_022d016c[];
extern int data_ov002_022cd73c[];
extern unsigned int Card_GetLevel(int id);
extern int Card_GetFrame(int unused0), Card_IsMonster(int x), Card_IsToken(int unused0), Card_IsElementalHero(int id), func_0202effc(int x);
extern void func_ov002_021b0c04(int self,int arg1);
extern void func_ov002_021b1f20(int a0,int a1,int a2,int a3,int a4);
extern void func_ov002_021b212c(int idx,int val,int flag);
extern int Ov002_CardHasAttribute(int a,int b);
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern void Ov002_RemoveCardAt(int player,int kind,int extra);
extern void Ov002_PlaceCardAt(int arg0,int kind,int v,struct Rec *p);
extern int Ov002_IsCardActiveAt(int a0,int a1,int a2);
extern void Ov002_AddToActiveCardCounters(int player,int arg1,int arg2), Ov002_SetActiveCardFlag5(int player,int arg);
extern int Ov002_GetBattlePositionAt(int player,int kind,int extra), func_ov002_021c988c(int player,int kind,int extra);
extern int func_ov002_0229ade0(int a,int b,int c,int d), Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandDestroyInBattle(void) {
    int player = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
    int kind = data_ov002_022ce950.kind;
    int dest = data_ov002_022ce950.dest;
    int opt = (data_ov002_022ce950.opt & 1) ? 1 : 0;
    Rec *p = player == gOv002_Battle.a && kind == gOv002_Battle.c ? &gOv002_SavedBattleSlots : &gOv002_SavedTargetSlot;
    int id = p->id;
    int i;
    Packed from,to;
    switch (data_ov002_022ce950.state) {
    case 0:
        func_ov002_0229ade0(0x1e,player,kind,p->hi * 2 + p->flag13);
        data_ov002_022ce950.state++; data_ov002_022ce950.timer=0; return;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x1e)) return;
        data_ov002_022ce950.state++; return;
    case 2:
        p->b18=opt; p->b19=1; p->b17=1; p->b20=0;
        if (dest==15) p->b21=0;
        if (dest==14 && Card_IsToken(p->id)==0) {
            if (kind<5 && dest==14 && Card_IsMonster(p->id)!=0) {
                if (player==p->flag13) *(unsigned int *)(data_ov002_022cf288+(player&1)*0x868)|=0x2000000;
                if ((int)Card_GetLevel(p->id)>=8) func_ov002_021b1f20(player,11,1,0x165a,0);
                Ov002_AddToActiveCardCounters(0,0x14bf,1<<(p->flag13<<3));
                Ov002_AddToActiveCardCounters(1,0x14bf,1<<(p->flag13<<3));
                if (Ov002_CardHasAttribute(p->id,4)) Ov002_SetActiveCardFlag5(player,0x1762);
                if (func_0202effc(p->id)) for (i=5;i<10;i++) if (Ov002_IsCardActiveAt(player,i,0x1972)) func_ov002_021b1f20(player,i,1,0x1972,0);
                if ((*(unsigned int *)((char *)p+0x10) >> 25) & 1) func_ov002_021b212c(*(u16 *)(data_ov002_022cf282+(player&1)*0x868),0x197d,0);
            }
            Ov002_AddToActiveCardCounters(0,0x1361,1<<(p->flag13<<3));
            Ov002_AddToActiveCardCounters(1,0x1361,1<<(p->flag13<<3));
            if (Card_IsMonster(p->id)) Ov002_SetActiveCardFlag5(1-p->flag13,0x1574);
        }
        if (dest==15 && Card_IsToken(p->id)==0) { Ov002_AddToActiveCardCounters(0,0x16da,1); Ov002_AddToActiveCardCounters(1,0x16da,1); }
        if (Card_IsMonster(id) && (int)Card_GetLevel(id)<=2 && !Card_GetFrame(id)) func_ov002_021b1f20(player,11,1,0x17b2,0);
        if (Card_IsElementalHero(id)) func_ov002_021b1f20(player,11,2,0x19b8,0);
        Ov002_CopyCardWord((int *)&data_ov002_022cf168,(const int *)p);
        if (player==(data_ov002_022cd73c[1]^1) && opt) {
            func_ov002_021b0c04(15,1);
            if (*(int *)(data_ov002_022d016c+0xcec)==player) func_ov002_021b0c04(16,1);
            if (dest==15 && !Card_IsToken(id)) { func_ov002_021b0c04(0x26,1); if (Card_IsMonster(data_ov002_022ce950.card.id)) func_ov002_021b0c04(0x27,1); }
            if (dest==13 && !Card_IsToken(id)) { func_ov002_021b0c04(0x2c,1); func_ov002_021b0c04(0x2a,1); }
        }
        if (player==gOv002_Battle.a && kind==gOv002_Battle.c) gOv002_Battle.e=0;
        else if (player==gOv002_Battle.b && kind==gOv002_Battle.d) gOv002_Battle.f=0;
        from.player=(u16)player; from.kind=(u16)kind; from.extra=0xff; from.flag15=*(u16 *)((char *)p+6); from.flag14=*(u16 *)((char *)p+8);
        to.player=(u16)data_ov002_022ce950.card.flag13; to.kind=(u16)dest; to.extra=(u16)(dest!=13);
        Ov002_RemoveCardAt(from.player,from.kind,from.extra);
        Ov002_PlaceCardAt(to.player,to.kind,to.extra,&data_ov002_022cf168);
        to.flag15=(u16)Ov002_GetBattlePositionAt(to.player,to.kind,to.extra);
        to.flag14=(u16)func_ov002_021c988c(to.player,to.kind,to.extra);
        func_ov002_0229ade0(0x18,0x70000 | (u16)(data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.flag13),*(u16 *)&from,*(u16 *)&to);
        data_ov002_022ce950.state++; return;
    case 3:
        func_ov002_0229ade0(0x4a,player,data_ov002_022ce950.card.hi*2+data_ov002_022ce950.card.flag13,0);
        data_ov002_022ce950.state++; return;
    case 4:
        if (!Ov002_IsScreenCommandBusy(0x4a)) data_ov002_022ce950.active=0;
    }
}




