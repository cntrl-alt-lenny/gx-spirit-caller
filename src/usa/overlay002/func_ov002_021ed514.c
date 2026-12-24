#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; u16 rest:15; u16 flag:1; u16 rest2:15; u16 pad[3]; u16 level; } Card;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;

extern int Card_IsToken(int unused0);
extern int Card_IsUnion(int unused0);
extern int Card_IsArchfiend(int x);
extern int Card_IsNinja(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsAncientGear(int x);
extern int Ov002_IsNormalMonsterInSlot(int arg0,int arg1);
extern int Ov002_GetSlotCardId(int a,int b);
extern int Ov002_SlotMatchesCardId(int a,int b,int c);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int Ov002_PassesAttackRestrictions(int a,int b,int c);
extern int Ov002_PassesDirectAttackRestrictions(int a,int b);
extern int func_ov002_021c1d64(Card021c1e44 *a0,int a1,int a2);
extern int func_ov002_021c1e10(Card *card,int side,int slot);
extern int Ov002_GetSlotAttack(int a,int b);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
int func_ov002_021ed514(Card *self,int player,int idx) {
    int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if(player!=self->side) return 0;
    if(idx>=5) return 0;
    if(data_ov002_022cf08c.players[player & 1].slots[idx].active==0) return 0;
    if(id==0) return 0;
    if(func_ov002_021c1e10(self,player,idx)==0) return 0;
    if(func_ov002_021c1d64((Card021c1e44 *)self,player,idx)!=0) return 0;
    switch(self->id) {
    case 0x1475:
        if(Ov002_SlotMatchesCardId(player,idx,0xfbc)!=0) return 1;
        if(Ov002_GetSlotType(player,idx)==0x13) return 1;
        break;
    case 0x14fc: return Ov002_SlotMatchesCardId(player,idx,0x1414);
    case 0x15f7: return Card_IsUnion(id);
    case 0x15ff:
        if(Ov002_GetSlotType(player,idx)==0x12 && Ov002_GetSlotLevel(player,idx)>=7 && Ov002_PassesAttackRestrictions(player,idx,1)!=0) return 1;
        return 0;
    case 0x169b: return Ov002_SlotMatchesCardId(player,idx,0x1691);
    case 0x16a2: return Card_IsArchfiend(Ov002_GetSlotCardId(player,idx));
    case 0x175d: {
        int type=Ov002_GetSlotType(player,idx);
        switch(type) { case 7: case 15: return 1; }
        return 0;
    }
    case 0x179f:
        if(Ov002_IsNormalMonsterInSlot(player,idx)!=0 && Card_IsToken(id)==0 && Ov002_CanTribute(player,player,idx)!=0) return 1;
        return 0;
    case 0x17b8:
        if(Ov002_IsNormalMonsterInSlot(player,idx)!=0 && Ov002_GetSlotLevel(player,idx)<=2 && Card_IsToken(id)==0 && Ov002_CanTribute(player,player,idx)!=0) return 1;
        return 0;
    case 0x17f6: return Ov002_SlotMatchesCardId(player,idx,0xff8);
    case 0x17ff: return Card_IsNinja(Ov002_GetSlotCardId(player,idx));
    case 0x1819:
        if(data_ov002_022cf08c.players[player & 1].slots[idx].value!=0) return 0;
        return Ov002_GetSlotType(player,idx)==0x12;
    case 0x1889: return Ov002_GetSlotType(player,idx)==0xb;
    case 0x1890: {
        int i;
        for(i=0;i<=4;i++) {
            if(i==idx) continue;
            if(data_ov002_022cf08c.players[player & 1].slots[i].card.id!=0 && data_ov002_022cf08c.players[player & 1].slots[i].active!=0 && data_ov002_022cf08c.players[player & 1].slots[i].value==0) return 1;
        }
        return 0;
    }
    case 0x1893:
        if(Ov002_PassesDirectAttackRestrictions(player,idx)==0) return 0;
        if(self->flag) return 1;
        if(Ov002_GetSlotType(player,idx)==2 && Ov002_GetSlotAttack(player,idx)<=2000) return 1;
        return 0;
    case 0x18cb: return Ov002_GetSlotLevel(player,idx)<self->level;
    case 0x195b: return Ov002_SlotMatchesCardId(player,idx,0x18a6);
    case 0x19ab: return Card_IsElementalHero(Ov002_GetSlotCardId(player,idx));
    case 0x19dc: return Card_IsToken(id)==0;
    case 0x1a32: return Ov002_SlotMatchesCardId(player,idx,0x1a1c);
    case 0x1abb: return Card_IsAncientGear(Ov002_GetSlotCardId(player,idx));
    }
    return 0;
}
