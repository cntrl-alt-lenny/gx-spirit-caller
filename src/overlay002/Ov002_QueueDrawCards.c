#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct E { u32 id:13; u32 player:1; u32 middle:8; u32 index:8; u32 end:2; };
struct Flags { u32 copy:9; u32 player:1; u32 reason:1; u32 rest:21; };
struct G { char pad[0xcec]; int turnPlayer; int padCf0[2]; int phase; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern char data_ov002_022cf180[];
extern struct G data_ov002_022d016c;
extern unsigned int Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_SlotHasCurrentTurnEffectValue(int player,int slot,int effectId,int value);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_CountActiveMonstersOfIncludingBattle(int self,int id);
extern void Ov002_QueueCommand(u16 command,u16 b,u16 c,u16 d);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueUpdateEffectNodeToClear(int a,int b,int c,int d);
extern void Ov002_QueueShowActiveCardEffects(int player,int cardId);
extern void Ov002_QueueShowCardEffect(int player,int cardId);
extern void Ov002_QueueSendCardId(int player,int cardId);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_QueueShowHandCard(int player,int copy);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern int func_ov002_021fbf30(int val);
extern void Ov002_RecordEvent(int event,u32 details);
extern void Ov002_AddCountersToActiveCardsOf(int player,int cardId,int amount);
#define COPY_AT(p) ((p)->player + ((p)->index << 1))
int Ov002_QueueDrawCards(int player, int count, int reason) {
    int a,b,special,any,overflow;
    unsigned long offset;
    u32 other;
    int i;
    int id;
    struct E *p;
    struct Flags flags, flags2;
    a=Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x123b);
    b=Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x188c);
    offset=Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x18d5);
    special=reason==0x1209 ? 1:0;
    any=offset | (b | (special | a));
    offset=(player&1)*0x868;
    overflow=(u32)count > *(u32 *)(data_ov002_022cf17c+offset) ? 1:0;
    if(count<=0) return 0;
    if(data_ov002_022d016c.phase!=0) {
        other=1-player;
        if(Ov002_CountActiveMonstersOfIncludingBattle(other,0x178b)!=0) {
            Ov002_QueueShowActiveCardEffects(other,0x178b);
            return 0;
        }
    } else if(player==data_ov002_022d016c.turnPlayer) {
        if(Ov002_SlotHasCurrentTurnEffectValue(player,PLAYER_EFFECTS,0x1885,0)!=0) {
            Ov002_QueueShowCardEffect(1-player,0x1885);
            return 0;
        }
    }
    func_ov002_021e2b3c();
    i=0;
    if(count>0) {
    p=(struct E *)(data_ov002_022cf16c+offset+0x260);
    do {
        int packed=player ? DUEL_CMD_PLAYER_BIT : 0;
        int flag=reason?1:0;
        packed |= DUEL_CMD_DRAW_CARDS;
        Ov002_QueueCommand((u16)packed,(u16)flag,1,0);
        if(!overflow) {
            flags.player=player;
            flags.reason=reason!=0;
            flags.copy=COPY_AT(p);
            Ov002_RecordEvent(0x19,*(u32 *)&flags);
            if(any) {
                id=p->id;
                Ov002_QueueSendCardId(player,id);
                Ov002_QueueShowHandCard(player,COPY_AT(p));
                if(a && Card_IsMonster(id) && Card_GetAttack(id)>=0x5dc)
                    Ov002_AddPlayerEffect(player,0x123b,2,(u16)COPY_AT(p));
                if(b && Card_IsMonster(id) && Card_GetAttackOrUnknown(id)<=0x5dc) {
                    if(!Ov002_SlotHasEffectValue(player,PLAYER_EFFECTS,0x12a1,COPY_AT(p)))
                        Ov002_AddPlayerEffect(player,0x188c,2,(u16)COPY_AT(p));
                }
                if(special && Card_GetType(id)==0x16)
                    Ov002_AddPlayerEffect(player,0x1209,2,(u16)COPY_AT(p));
            }
            switch(p->id) {
            case 0x12a1:
                if(Ov002_SlotHasEffectValue(player,PLAYER_EFFECTS,0x12a1,COPY_AT(p))) {
                    if(!Ov002_TryTriggerEffect((((u32)player<<31)&0x80000000)|0x2500000|0x30000000|
                            (u16)p->id,(u16)COPY_AT(p),*(u32 *)&flags))
                        Ov002_QueueUpdateEffectNodeToClear(player,PLAYER_EFFECTS,0x12a1,COPY_AT(p));
                }
                break;
            case 0x17cc:
                if(reason) Ov002_TryTriggerEffect((((u32)player<<31)&0x80000000)|0x500000|(u16)p->id,
                        (u16)COPY_AT(p),0);
                break;
            }
        }
        p++; i++;
    } while(i<count);
    }
    func_ov002_021e2c5c();
    if(overflow) return 0;
    Ov002_AddCountersToActiveCardsOf(player,0x1405,1);
    other=1-player;
    {
        struct E *q;
        u32 triggerBase;
        int k;
        q=(struct E *)(data_ov002_022cf16c+(other&1)*0x868+0x94);
        triggerBase=(((u32)other<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=5;k<10;k++,q=(struct E *)((char *)q+0x14)) {
            if(Ov002_IsCardActiveAt(other,k,0x1353)) {
                flags2.player=player;
                flags2.reason=1;
                flags2.copy=0;
                u32 packed=triggerBase|((u32)((unsigned long long)k<<16)&0x1f0000);
                Ov002_TryTriggerEffect(packed|(u16)q->id,(u16)COPY_AT(q),*(u32 *)&flags2);
            }
        }
    }
    if(reason) {
        int amount;
        int k;
        struct E *r;
        char *q;
        int side=0;
        amount=count<<(player*8);
        for(;side<2;side++) {
            r=(struct E *)(data_ov002_022cf16c+(side&1)*0x868+0x94);
            q=data_ov002_022cf16c+(side&1)*0x868+0x64;
            for(k=5;k<10;r=(struct E *)((char *)r+0x14),q+=0x14,k++) {
                if(r->id==0x1802 && *(u16 *)(q+0x38)!=0 && !((*(u32 *)(q+0x40)>>1 | *(u32 *)(q+0x40)>>2)&1))
                    Ov002_QueueAddSlotEffect(side,k,0x1802,1,(u16)amount);
            }
        }
    }
    if(!reason && Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x1911)) {
        struct E *r;
        u32 triggerBase;
        int k;
        r=(struct E *)(data_ov002_022cf16c+offset+0x30);
        triggerBase=(((u32)player<<31)&0x80000000)|0x2200000|0x30000000;
        for(k=0;k<=4;k++,r=(struct E *)((char *)r+0x14)) {
            if(Ov002_IsCardActiveAt(player,k,0x1911))
                Ov002_TryTriggerEffect(triggerBase|((u32)((unsigned long long)k<<16)&0x1f0000)|0x1911,
                        (u16)COPY_AT(r),0);
        }
    }
    if(data_ov002_022d016c.phase==0 && data_ov002_022d016c.turnPlayer==player) {
        char *q;
        struct E *r;
        u32 triggerBase;
        char *localbase;
        int k;
        localbase=data_ov002_022cf16c+offset;
        any=(((u32)player<<31)&0x80000000);
        {
            q=localbase+0x64;
            r=(struct E *)(localbase+0x94);
            triggerBase=any|0x200000;
            for(k=5;k<10;k++,q+=0x14,r=(struct E *)((char *)r+0x14)) {
                if(Ov002_IsCardActiveAt(player,k,0x16cd) && !((*(u32 *)(q+0x40)>>5)&1)) {
                    if(Ov002_TryTriggerEffect(triggerBase|((u32)((unsigned long long)k<<16)&0x1f0000)|
                            0x16cd,(u16)COPY_AT(r),0))
                        Ov002_QueueSetSlotFlag(player,k,5,1);
                }
            }
        }
        {
            int copy;
            struct E *t;
            u32 trigger;
            player=0;
            if((u32)player<*(u32 *)(data_ov002_022cf180+offset)) {
                t=(struct E *)(localbase+0x418);
                trigger=any|0x4e1a61;
                do {
                    copy=COPY_AT(t);
                    if(t->id==0x1a61 && !((*(u32 *)t<<10)>>31) && !func_ov002_021fbf30(copy))
                        Ov002_TryTriggerEffect(trigger,(u16)copy,0);
                    player++; t++;
                } while((u32)player<*(u32 *)(localbase+0x14));
            }
        }
    }
    for(i=0;i<=4;i++) {
        if(Ov002_IsCardActiveAt(other,i,0x1817))
            Ov002_QueueAddSlotEffect(other,i,0x1817,3,0);
    }
    return 1;
}
