#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 unused:6, key:9, spare:1; } Card;
typedef struct { int pad; int side; } Context;
typedef struct { char pad[0x5d4]; u32 count; char pad2[4]; unsigned char tags[32]; } List;
typedef struct { u32 index:9, rest:23; } Value;
extern Context data_ov002_022cd65c;

extern List data_ov002_022ce1a8;
extern Value data_ov002_022ce7a4[];

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_GetFlipKind(int id);
extern int IsValue12D3Or147E(int card);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_BattleSlotHasEffect(int player,int slot,int effectId);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_SlotHasCurrentTurnEffectValue(int player,int slot,int effectId,int value);
extern int Ov002_GetSlotEffectValue(int player,int slot,int effectId);
extern int func_ov002_021b77d8(int id);
extern u32 Ov002_FindCard(int copy);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveMonstersIncludingBattle(int arg0);
extern int Ov002_IsSlotProhibited(int side,int zone);
extern int Ov002_IsCardProhibited(int a,int b);
extern int Ov002_GetDiscardCostCount(u16 *p);
#define FAIL goto reject;
int Ov002_IsActivationProhibited(Card *self) {
    int side = self->side ^ self->flip;
    int flags;
    int player;
    int zone;
    unsigned int i;
    if(self->zone <= 4) { if(Ov002_IsSlotProhibited(self->side,self->zone) == 0) { } else FAIL }
    else { if(Ov002_IsCardProhibited(self->id,self->key)) FAIL }
    if(!Card_IsMonster(self->id) || (self->zone >= 5 && self->zone <= FIELD_SLOT)) {
        if(Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x1407)) FAIL
        if(self->zone <= FIELD_SLOT) { if(Ov002_SlotHasEffect(self->side,self->zone,0x19ae)) FAIL }
    }
    if(IsValue12D3Or147E(self->id)) return 0;
    if(self->zone <= 4) {
        u32 pair=Ov002_FindCard(self->key);

        if((u16)(pair>>16)) { if(Ov002_BattleSlotHasEffect((unsigned char)pair,(unsigned char)((u16)pair>>8),0x1944) == 0) { } else FAIL }
        else { if(Ov002_SlotHasEffect((unsigned char)pair,(unsigned char)((u16)pair>>8),0x1944)) FAIL }
    }
    if(Ov002_SlotHasEffectValue(data_ov002_022cf08c.turnPlayer,PLAYER_EFFECTS,0x15ff,
            self->key)) FAIL
    if(Card_GetFlipKind(self->id)==1) { if(Ov002_CountActiveCards(0x148e)) FAIL }
    if(Ov002_CountActiveMonstersIncludingBattle(0x168a)) { if(Ov002_GetDiscardCostCount((u16 *)self)) FAIL }
    if(!Card_IsMonster(self->id) || (self->zone >= 5 && self->zone <= FIELD_SLOT)) {
        if(Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x1684)) FAIL
        if(Ov002_SlotHasEffectValue(side,PLAYER_EFFECTS,0x1679,2) == 0) { } else FAIL
    } else { if(Ov002_SlotHasEffectValue(side,PLAYER_EFFECTS,0x1679,1)) FAIL }
    if(self->mode==0 || self->mode==3) {
        flags=func_ov002_021b77d8(self->id);
        if(data_ov002_022cf08c.phase) {
            if(flags&1) { if(Ov002_CountActiveCardsOf(1-side,0x178b,-1)) FAIL }
            if(flags&2) { if(Ov002_CountActiveCardsOf(side,0x178b,-1) == 0) { } else FAIL }
        } else {
            if(Ov002_SlotHasCurrentTurnEffectValue(data_ov002_022cf08c.turnPlayer,PLAYER_EFFECTS,
                    0x1885,0)) {
                if(flags&1) { if(side==data_ov002_022cf08c.turnPlayer) FAIL }
                if(flags&2) { if(side!=data_ov002_022cf08c.turnPlayer) FAIL }
            }
        }
    }
    if(self->zone<=FIELD_SLOT || self->mode==0) {
        if(Card_GetType(self->id)==23) {
            for(player=0;player<2;player++) {
                for(zone=0;zone<=4;zone++) {
                    if(Ov002_IsCardActiveAt(player,zone,0x1296)) {
                        if(player!=self->side) FAIL
                        if(!Ov002_CountEnabledSlotLinksById(player,zone,0x12d3)) FAIL
                    }
                }
            }
            if(Ov002_CountActiveCards(0x1760)) FAIL
            if(Ov002_SlotHasEffect(1-self->side,PLAYER_EFFECTS,0x1840) == 0) { } else FAIL
        } else {
            if(!Card_IsMonster(self->id)) {
                if(self->zone>=5 || self->mode==0) {
                    if(Ov002_CountActiveCards(0x15da)) FAIL
                    if(Ov002_CountActiveCards(0x1765)) FAIL
                }
            }
        }
    }
    if(self->mode==0 && !Card_IsMonster(self->id)) {
        if(Ov002_SlotHasEffect(self->side,PLAYER_EFFECTS,0x18ab)) {
            u16 pair=Ov002_FindCard(Ov002_GetSlotEffectValue(self->side,PLAYER_EFFECTS,0x18ab));
            if((unsigned char)(pair>>8)<=10) FAIL
        }
        if(Ov002_SlotHasEffectValue(self->side,PLAYER_EFFECTS,0x1885,1)) FAIL
        if(Ov002_SlotHasEffect(self->side,PLAYER_EFFECTS,0x1a2a)) FAIL
    }
    if(self->mode==0 && Card_GetType(self->id)==22) {
        if(Ov002_CountEnabledSlotLinksById(self->side,self->zone,0x1390)) FAIL
        if(Ov002_SlotHasEffect(self->side,PLAYER_EFFECTS,0x13bd)) FAIL
        if(data_ov002_022cf08c.players[(1-self->side)&1].handCount==0) {
            if(Ov002_CountActiveCardsOf(1-self->side,0x1910,-1)) FAIL
        }
        if(Card_GetIcon(self->id)==5) { if(Ov002_CountActiveCardsOf(1-self->side,0x1722,-1)) FAIL }
        if(Ov002_SlotHasEffect(self->side,PLAYER_EFFECTS,0x1af7)) FAIL
    }
    if(self->mode==0 && Card_GetType(self->id)==23) {
        for(i=0;i<data_ov002_022ce1a8.count;i++) {
            if(data_ov002_022ce1a8.tags[i]==6) {
                switch(data_ov002_022cf08c.records[data_ov002_022ce7a4[i].index].id) {
                case 0x182f: case 0x1830: case 0x1831: case 0x1832: FAIL
                }
            }
        }
        if(Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x188e)) FAIL
        if(data_ov002_022cf08c.phase==3) {
            if(Ov002_CountActiveCardsOf(1-self->side,0x1833,-1)) FAIL
            if(Ov002_CountActiveCardsOf(1-self->side,0x1834,-1)) FAIL
            if(Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x19bb)) FAIL
        }
    }
    if(self->mode==0 && self->zone<=FIELD_SLOT) { if(Ov002_CountEnabledSlotLinksById(self->side,
            self->zone,0x184a)) FAIL }
    if((self->mode==0 || self->mode==2) && !Card_IsMonster(self->id)) {
        if(Ov002_SlotHasEffectValue(side,PLAYER_EFFECTS,0x1664,self->key)) FAIL
        if(Ov002_SlotHasEffectValue(side,PLAYER_EFFECTS,0x16dd,self->id)) FAIL
    }
    return 0;
reject:
    if(side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 20;
    return 1;
}
