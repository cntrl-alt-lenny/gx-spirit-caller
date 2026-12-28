#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
struct Card { unsigned int pad:21; unsigned int flag:1; unsigned int rest:10; };
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_BattleSlotHasEffect(int player,int slot,int effectId);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountMonstersIncludingBattle(int player);
extern int Ov002_IsCardVisible(int player,int area,int index);
extern int Ov002_GetBattlePositionAt(int player,int area,int index);
extern void *Ov002_GetCardWord(int player,int area,int index);
extern int Ov002_IsCardNegatedByField(int player,int id);
extern int Ov002_GetGraveEffectSides(Ov002Effect *effect);
extern int Ov002_CountSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountBattleLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledBattleLinksById(int player,int slot,int sourceId);
int Ov002_IsCardEffectNegated(Ov002Effect *self) {
    unsigned int loc;
    int flags;
    if (Card_IsMonster(self->id) && Card_IsEffectMonster(self->id)) {
        loc = Ov002_FindCard(self->copy);
        if (Card_GetFlipKind(self->id) == 1) {
            if (Ov002_CountActiveCards(0x148e)) return 1;
            if (Ov002_CountActiveCards(0x14da)) return 1;
            if ((unsigned char)((u16)loc >> 8) <= 4 && self->category == 1) {
                int extra = (u16)(loc >> 16);
                if ((u16)extra) {
                    if (Ov002_BattleSlotHasEffect(self->player,self->slot,0x1433)) return 1;
                }
                if (!(u16)extra) {
                    if (Ov002_SlotHasEffect(self->player,self->slot,0x1433)) return 1;
                }
            }
        }
        if (self->category != 2 && (unsigned char)((u16)loc >> 8) <= 4) {
            int extra = (u16)(loc >> 16);
            int kind = (unsigned char)((u16)loc >> 8);
            int argextra = (u16)extra;
            int player = (unsigned char)loc;
            if (Ov002_IsCardVisible(player,kind,argextra)) {
                if (Ov002_CountActiveCards(0x166c)) return 1;
                if (Ov002_SlotHasEffect(0,PLAYER_EFFECTS,0x12bf)) {
                    if (Ov002_GetBattlePositionAt(player,kind,argextra)) return 1;
                }
                if ((u16)extra) {
                    if (Ov002_BattleSlotHasEffect(player,kind,0x1944)) return 1;
                    if (Ov002_CountEnabledBattleLinksById(player,kind,0x1a9b)) return 1;
                    if (Ov002_CountBattleLinksById(player,kind,0x1a6d)) return 1;
                } else {
                    if (Ov002_SlotHasEffect(player,kind,0x1944)) return 1;
                    if (Ov002_CountEnabledSlotLinksById(player,kind,0x1a9b)) return 1;
                    if (Ov002_CountSlotLinksById(player,kind,0x1a6d)) return 1;
                }
            }
        }
        if (self->slot <= 4 || self->slot > 10) {
            if (Ov002_SlotHasEffectValue(self->player,PLAYER_EFFECTS,0x1679,1)) return 1;
        }
        if (loc != 0x1000) {
            if (((struct Card *)Ov002_GetCardWord((unsigned char)loc,(unsigned char)((u16)loc >> 8),(u16)(loc >> 16)))->flag) return 1;
        }
    } else {
        if (Card_GetType(self->id) == 0x17) {
            unsigned int other = Ov002_FindCard(self->copy);
            if (other != 0x1000) {
                if (((struct Card *)Ov002_GetCardWord((unsigned char)other,(unsigned char)((u16)other >> 8),(u16)(other >> 16)))->flag) return 1;
            }
        }
    }
    if (self->slot <= 10) {
        if (Ov002_CountMonstersIncludingBattle(self->player) == 3) {
            if (Ov002_CountActiveCardsOf(1-self->player,0x1955,-1)) return 1;
        }
    }
    if (!Card_IsMonster(self->id)) {
        if (Ov002_SlotHasEffectValue(self->player,PLAYER_EFFECTS,0x1679,2)) return 1;
    }
    if ((self->slot >= 5 && self->slot <= 10) || self->category == 0) {
        if (Ov002_IsCardNegatedByField(self->player,self->id)) return 1;
    }
    if (Ov002_CountActiveCards(0x159d) && self->id != 0x15ac) {
        flags = Ov002_GetGraveEffectSides(self);
        if (flags & 1) {
            if (!Ov002_CountActiveCardsOf(self->player,0x158b,-1)) return 1;
        }
        if (flags & 2) {
            if (!Ov002_CountActiveCardsOf(1-self->player,0x158b,-1)) return 1;
        }
    }
    if (self->category == 2 && self->slot == 14) {
        if (Ov002_CountActiveCards(0x17b9)) return 1;
    }
    return 0;
}



