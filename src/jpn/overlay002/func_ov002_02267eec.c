typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Card { u32 id:13; u32 flag:1; u32 mid:8; u32 high:8; u32 tail:2; };
struct Global { char pad[0xcec]; int player; char gap[0x30]; u32 state; u32 row, slot; char gap2[0x18]; int result; char gap3[0x28]; int a,b,c; };
struct Entry { struct Card card; u32 pad; u16 active, pad2; u32 pad3, flags; };
struct Player { int life, p4, p8, count; char pad[32]; struct Entry cards[10]; char tail[1904]; };
struct Flags { char pad[0x488]; int flag; };
struct Node { u16 id;
    union {
        struct { u16 kind:4, count:4, rest:8; } state;
        struct { u16 kind:4, flag:1, turns:3, rest:8; } timer;
    } bits;
    u16 value, next; };
extern struct Global data_ov002_022d008c;
extern struct Flags data_ov002_022ce1a8;
extern struct Player data_ov002_022cf08c[];
#define P(n) data_ov002_022cf08c[(n)&1]
#define E(n,i) P(n).cards[i]
extern char data_ov002_022cf1a8[], data_ov002_022cf0cc[], data_ov002_022cf0c4[], data_ov002_022cf1a2[];
extern struct Node data_ov002_022d0570[];
extern int data_ov002_022cd664[];
extern int (*data_ov002_022c83b4[])(int);
extern int (*data_ov002_022c83c4[])(int);
extern int Card_GetName(int);
extern int Card_IsMonster(int);
extern void func_ov002_021ae320(int,int);
extern int Ov002_AskYesNo(int);
extern int func_ov002_021b30d8(int,int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int func_ov002_021b3fb8(int,int,int);
extern int Ov002_GetSlotEffectValue(int,int,int);
extern int Ov002_FindCard(int);
extern int Ov002_GetSlotCounterBelowLimit(int,int);
extern int Ov002_CanIncreaseSlotCounter(int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountTributableMonstersExcept(int,int);
extern int Ov002_CountSpellCountersOf(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void func_ov002_021d9054(int,int,int);
extern void func_ov002_021d90f0(int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern void func_ov002_021dea38(int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueShowCardEffect(int,int);
extern void Ov002_QueueLoseLifePointsAsCost(int,int);
extern int Ov002_QueueLoseLifePointsByEffect(int,int,int,int);
extern void Ov002_QueueHandShuffle(int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_02244efc(int,u32);
extern void func_ov002_02253c44(int,int,int);
extern void func_ov002_02253dbc(int,int);
extern void func_ov002_022559e0(int,int,int);
extern void func_ov002_02259204(int);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02267d0c(int);
extern int func_ov002_02267e58(int,int,int);
extern int func_ov002_02267ea8(int,int,int);
extern int func_ov002_02280870(int);
/* This formatter accepts either a string pointer or a small text ID. */
extern void Ov002_FormatText(char *,const char *,const char *);
extern void func_ov002_0229ce00(char *,const char *,int);
#define SELF (*(struct Player *)((char *)data_ov002_022cf08c+(player&1)*0x868))
#define G data_ov002_022d008c
int func_ov002_02267eec(void) {
    int id, remove;
    int slot;
    int player=G.player;
    unsigned skip=1;
    int marked=(*(u32 *)(data_ov002_022cf1a8+(player&1)*0x868)>>24)&1;
    u32 i;
    char msg3[0x100], msg2[0x100], msg1[0x100], msg0[0x100];
    if (!marked && func_ov002_021b3fb8(player,11,0x137e)==0) skip=0;
    switch (G.state) {
    case 0:
        if(skip) {
            if(!marked) func_ov002_021ae320(player,0x134);
            G.state=200;
            return 0;
        }
        Ov002_QueueCommand((u16)((player?0x8000:0)|13),0,0,0);
        G.state++;
        G.row=0;
        G.slot=0;
        return 0;
    case 1:
        for(i=0;i<4;i++) if(!data_ov002_022c83b4[i](player)) return 0;
        while(G.row<0x43) {
            if(!data_ov002_022c83c4[G.row](player)) return 0;
            G.slot=0;
            G.row++;
        }
        G.state++;
        return 0;
    case 2:
        func_ov002_02244efc(2,0);
        data_ov002_022ce1a8.flag=0;
        G.state++;
        return 0;
    case 3:
        if(data_ov002_022ce1a8.flag) {G.state--;return 0;}
        for(i=0;i<4;i++) if(!data_ov002_022c83b4[i](player)) return 0;
        G.state=100;
        return 0;
    case 100:
        G.row=0; G.slot=0; G.state++;
    case 101: {
        while(G.row<2) {
            for(;G.slot<10;G.slot++) {
                slot=G.slot;
                int row=G.row;
                int who=player^row;
                struct Player *other=&P(player^row);
                if(other->cards[slot].card.id && other->cards[slot].active) {
                    id=Ov002_GetSlotCardId(who,slot);
                    remove=0;
                    if(Card_IsMonster(id)) { if(slot<5) { /* monster slot */ } else continue; }
                    else { if(slot<5) continue; }
                    {
                        switch(id) {
                        case 0x1358: case 0x144a:
                            if(who==player) {
                                Ov002_QueueCardActivation(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                                if(Ov002_CountTributableMonstersExcept(player,(u16)((u8)player|((u8)slot<<8)))>0) {G.state=120;return 0;}
                                remove=1;
                            }
                            break;
                        case 0x134a: case 0x1360: case 0x1381: case 0x13f4: case 0x13f9: case 0x151a: case 0x1639:
                            if(who==player) {
                                Ov002_QueueCardActivation(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                                if(SELF.life<=func_ov002_02267d0c(id)) remove=1;
                                else {G.state=110;return 0;}
                            }
                            break;
                        case 0x161b:
                            Ov002_QueueCardActivation((player^row),slot,other->cards[slot].card.high*2+other->cards[slot].card.flag);
                            if(!Ov002_CountSpellCountersOf((player^row))) remove=1;
                            else {G.state=130;return 0;}
                            break;
                        }
                        if(remove) Ov002_DestroySlotByCardId((player^row),slot,0,0);
                    }
                }
            }
            G.slot=0;
            G.row++;
        }
        G.state++;
        return 0;
    }
    case 102: {
        for(;G.slot<10;G.slot++) {
            slot=G.slot;
            int id,remove;
            if(SELF.cards[slot].card.id && SELF.cards[slot].active) {
                id=Ov002_GetSlotCardId(player,slot);
                remove=0;
                if(Card_IsMonster(id)) { if(slot<5) { /* monster slot */ } else continue; }
                else { if(slot<5) continue; }
                {
                    switch(id) {
                    case 0x168c: case 0x168d: case 0x168e: case 0x168f: case 0x1690: case 0x1691: case 0x1692:
                        if(!Ov002_CountActiveCards(0x169f)) {
                            int cost;
                            Ov002_QueueCardActivation(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                            if(SELF.life<func_ov002_02267d0c(id)) remove=1;
                            else {
                                cost=func_ov002_02267d0c(id);
                                Ov002_QueueLoseLifePointsAsCost(player,cost);
                                if(func_ov002_021b30d8(player,G.slot,0x16a2,player) && P((1-player)).life>=cost) Ov002_QueueLoseLifePointsAsCost((1-player),cost);
                                if(func_ov002_021b30d8(player,G.slot,0x16a2,(1-player)) && SELF.life>=cost*2) Ov002_QueueLoseLifePointsAsCost(player,cost);
                            }
                        }
                        break;
                    case 0x1afc:
                        Ov002_QueueCardActivation(player,slot,SELF.cards[slot].card.high*2+SELF.cards[slot].card.flag);
                        if(SELF.life<func_ov002_02267d0c(id)) remove=1;
                        else Ov002_QueueLoseLifePointsAsCost(player,func_ov002_02267d0c(id));
                        break;
                    }
                    if(remove) {
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                        G.slot++;return 0;
                    }
                }
            }
        }
        G.state=150;return 0;
    }
    case 110: {
        int id=Ov002_GetSlotCardId(player,G.slot);
        if(data_ov002_022cd664[player]==1) {
            G.result=1;
            switch(id) {
            case 0x1381: G.result=SELF.life>0x1770;break;
            case 0x1360: G.result=func_ov002_02280870(player)<=0;break;
            case 0x1639: G.result=func_ov002_02280870(player)<0;break;
            }
            {
                u32 flags=*(u32 *)(data_ov002_022cf0cc+(player&1)*0x868+G.slot*20);
                int active=*(u16 *)(data_ov002_022cf0c4+(player&1)*0x868+G.slot*20);
                if(!(active & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1))) G.result=0;
            }
        } else {
            Ov002_FormatText(msg2,(const char *)0xe8,(const char *)Card_GetName(id));
            func_ov002_0229ce00(msg3,msg2,func_ov002_02267d0c(id));
            Ov002_AskYesNo((int)msg3);
        }
        G.state++;return 0;
    }
    case 111:
        if(G.result) Ov002_QueueLoseLifePointsAsCost(player,func_ov002_02267d0c(Ov002_GetSlotCardId(player,G.slot)));
        else Ov002_DestroySlotByCardId(player,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 120:
        if(data_ov002_022cd664[player]==1) {G.result=0;G.state++;return 0;}
        Ov002_FormatText(msg1,(const char *)0xe9,(const char *)Card_GetName(Ov002_GetSlotCardId(player,G.slot)));
        Ov002_AskYesNo((int)msg1);
        G.state++;return 0;
    case 121:
        if(G.result) {G.state++;func_ov002_02259204((int)func_ov002_02267e58);return 0;}
        Ov002_DestroySlotByCardId(player,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 122:
        if(Ov002_IsTargetPicked()) {
            func_ov002_021dea38(G.a,G.b+G.c);
            G.slot++;G.state=101;return 0;
        }
        G.state=120;return 0;
    case 130: {
        int who=player^G.row;
        if(data_ov002_022cd664[who]==1) {G.result=0;G.state++;return 0;}
        Ov002_FormatText(msg0,(const char *)0xdb,(const char *)Card_GetName(Ov002_GetSlotCardId(who,G.slot)));
        Ov002_AskYesNo((int)msg0);
        G.state++;return 0;
    }
    case 131:
        if(G.result) {G.state++;func_ov002_02259204((int)func_ov002_02267ea8);return 0;}
        Ov002_DestroySlotByCardId(player^G.row,G.slot,0,0);
        G.slot++;G.state=101;return 0;
    case 132:
        if(Ov002_IsTargetPicked()) {
            func_ov002_021d90f0(G.a,G.b+G.c,-1);
            G.slot++;G.state=101;return 0;
        }
        G.state=130;return 0;
    case 150: G.state=200;return 0;
    case 200: {
        for(slot=0;slot<5;slot++) {
            int id=E(player,slot).card.id;
            if(id && E(player,slot).active) {
                switch(id) {
                case 0xff9:func_ov002_02253c44(player,slot,skip);break;
                case 0x14ac:func_ov002_022559e0(player,slot,skip);break;
                }
            }
        }
        func_ov002_02253dbc(player,skip);
        for(slot=5;slot<10;slot++) {
            if(E(player,slot).card.id && E(player,slot).active && Ov002_CanIncreaseSlotCounter(player,slot)) {
                switch(E(player,slot).card.id) {
                case 0x130d:case 0x131a:case 0x180f:
                    func_ov002_021d9054(player,slot,1);break;
                case 0x159c:
                    func_ov002_021d9054(player,slot,1);
                    if(!skip && !((E(player,slot).flags>>6)&1) && Ov002_GetSlotCounterBelowLimit(player,slot)+1==2) {
                        int pair=Ov002_GetSlotEffectValue(player,slot,0x159c);
                        Ov002_QueueCardActivation(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                        Ov002_QueueCommand(0x3f,(u16)((pair&1)|0x1e|(((u32)pair&0x3ff)<<6)),(u16)((player&1)|0x16|((P(player).count&0x3ff)<<6)),0);
                    }
                    break;
                case 0x15a0:
                    func_ov002_021d9054(player,slot,1);
                    if(!skip && !((E(player,slot).flags>>6)&1)) {
                        int n=Ov002_GetSlotCounterBelowLimit(player,slot);
                        Ov002_QueueCardActivation(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        func_ov002_021e2a4c();
                        n=200<<n;
                        Ov002_QueueLoseLifePointsByEffect(player,n,0,0x15a0);
                        Ov002_QueueLoseLifePointsByEffect(1-player,n,1,0x15a0);
                        func_ov002_021e2b6c();
                    }
                    break;
                case 0x15ee:func_ov002_021d9054(player,slot,1);break;
                case 0x17a1:case 0x187c:
                    func_ov002_021d9054(player,slot,1);
                    if(!skip && Ov002_GetSlotCounterBelowLimit(player,slot)+1==2) {
                        Ov002_QueueCardActivation(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                    }
                    break;
                case 0x1aa9:
                    func_ov002_021d9054(player,slot,1);
                    if(!skip && Ov002_GetSlotCounterBelowLimit(player,slot)+1==3) {
                        Ov002_QueueCardActivation(player,slot,E(player,slot).card.high*2+E(player,slot).card.flag);
                        Ov002_DestroySlotByCardId(player,slot,0,E(player,slot).card.id);
                    }
                    break;
                case 0x1a7e:if(skip)func_ov002_021d9054(player,slot,1);break;
                }
            }
        }
        if(Ov002_SlotHasEffect(player,11,0x12c8)) {
            int next=*(u16 *)(data_ov002_022cf1a2+(player&1)*0x868);
            if(next) {
                do {
                    struct Node *node=data_ov002_022d0570+next;
                    next=node->next;
                    if(node->bits.timer.kind==1 && node->id==0x12c8) {
                        int turns=4-node->bits.timer.turns;
                        Ov002_QueueCommand((u16)((player?0x8000:0)|0x3b),0x12c8,1,turns);
                        if(!skip && node->bits.state.count==0) {
                            int value=node->value;
                            int pair=Ov002_FindCard(value);
                            if(((u8)((u16)pair>>8))==15) {
                                Ov002_QueueShowCardEffect(player,0x12c8);
                                Ov002_QueueCommand(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((SELF.count&0x3ff)<<6)),0);
                            }
                        }
                    }
                }while(next);
            }
        }
        if(Ov002_SlotHasEffect(player,11,0x1811)) {
            int next=*(u16 *)(data_ov002_022cf1a2+(player&1)*0x868);
            if(next) {
                do {
                    struct Node *node=data_ov002_022d0570+next;
                    next=node->next;
                    if(node->bits.timer.kind==1 && node->id==0x1811) {
                        int turns=2-node->bits.timer.turns;
                        Ov002_QueueCommand((u16)((player?0x8000:0)|0x3b),0x1811,1,turns);
                        if(!skip && node->bits.state.count==0) {
                            int value=node->value;
                            int pair=Ov002_FindCard(value);
                            if(((u8)((u16)pair>>8))==15) {
                                Ov002_QueueShowCardEffect(player,0x1811);
                                Ov002_QueueCommand(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((SELF.count&0x3ff)<<6)),0);
                                Ov002_QueueHandShuffle(player);
                            }
                        }
                    }
                }while(next);
            }
        }
        G.state++;return 0;
    }
    default:return 1;
    }
}
