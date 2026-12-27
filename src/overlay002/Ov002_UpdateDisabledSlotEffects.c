#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct Card { u32 id:13; u32 pad:8; u32 flag:1; u32 rest:10; };
struct State { int first[2], second[2], third[2]; int flag, field7, field8, field9, field10, field11; };
extern unsigned char data_ov002_022cf16c[];
extern void Ov002_CollectEffectNegationFlags(struct State *state);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
extern int IsValue12D3Or147E(int card);
extern int Ov002_SlotHasEffect(int player,int slot,int effectId);
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_IsSlotProhibited(int,int);
extern int Ov002_CountSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player,int slot,int sourceId);
extern int Ov002_IsTrapMonster(int a0,int a1);
extern int Ov002_IsEquipCardAt(int player,int slot,int id);
extern int Ov002_CountActiveAttackMonstersWithBattle(int self,int id);
extern int func_ov002_021b3434(int sourcePlayer,int sourceSlot,int player,int targetSlot);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_SetSlotEffectsDisabled(int,int,int);
int Ov002_UpdateDisabledSlotEffects(void) {
    struct State state;
    int player, slot, index, other;
    int changed = 0, has;
    struct Card *card;
    unsigned char *row, *otherrow;
    struct Card *othercard;
    int disabled, id;
    Ov002_CollectEffectNegationFlags(&state);
    for (player=0; player<2; player++) {
        row = data_ov002_022cf16c + (player & 1)*0x868;
        card = (struct Card *)(row+0x30);
        for (slot=0; slot<=FIELD_SLOT; slot++, card=(struct Card *)((char *)card+20), row+=20) {
            disabled=0;
            id=card->id;
            if (id && *(u16 *)(row+0x38) && !(((*(u32 *)(row+0x40)>>1)|(*(u32 *)(row+0x40)>>2))&1) && !IsValue12D3Or147E(id)) {
                if (slot<=4 && Card_IsEffectMonster(id) && !Ov002_SlotHasEffect(player,slot,0x1a5c)) {
                    int value=Ov002_GetSlotCardId(player,slot);
                    if (value==0x1437 || value==0x194e || value==0x19c3) {
                        if (state.third[player]) disabled = state.third[player] < *(u16 *)(row+0x34);
                    } else {
                        if (state.third[player]) disabled=1;
                        if (state.field11 && *(u16 *)(row+0x36)) disabled=1;
                    }
                    if (Ov002_IsSlotProhibited(player,slot)) disabled=1;
                    if (card->flag) disabled=1;
                    if (Card_GetFlipKind(id)==1) {
                        if (state.flag) disabled=1;
                        if (Ov002_SlotHasEffect(player,slot,0x1433)) disabled=1;
                    }
                    if (Ov002_SlotHasEffect(player,slot,0x1944)) disabled=1;
                    if (Ov002_CountSlotLinksById(player,slot,0x1a6d)) disabled=1;
                    if (Card_GetType(id)==9) {
                        if (Ov002_CountEnabledSlotLinksById(player,slot,0x1a9b)) disabled=1;
                    }
                }
                if (slot>=5 || Ov002_IsTrapMonster(player,slot)) {
                    if (Card_GetType(id)==0x17 && !((*(u32 *)(row+0x40)>>9)&1)) {
                        if (state.first[player]==2 && id!=0x1302) disabled=1;
                        else if (state.first[player]==1) disabled=1;
                        if (state.field7 && Card_GetIcon(id)==4) disabled=1;
                    } else {
                        if (state.second[player]) disabled=1;
                        if (state.field8 && Card_GetIcon(id)==4) disabled=1;
                    }
                    if (state.field10 && Ov002_IsEquipCardAt(player,slot,id)) disabled=1;
                    if (state.field9 && slot==FIELD_SLOT) disabled=1;
                    if (Ov002_SlotHasEffect(player,slot,0x17c2)) disabled=1;
                    if (!disabled) {
                        for (other=0; other<2; other++) {
                            has=Ov002_CountActiveAttackMonstersWithBattle(other,0x1a07);
                            otherrow=data_ov002_022cf16c+(other&1)*0x868;
                            index=0;
                            othercard=(struct Card *)(otherrow+0x30);
                            for (; index<=4; otherrow+=20, othercard=(struct Card *)((char *)othercard+20), index++) {
                                int value=Ov002_GetSlotCardId(other,index);
                                switch(value) {
                                case 0x1812:
                                    if (other!=player && Card_GetType(id)!=0x17) {
                                        u32 flags=*(u32 *)(otherrow+0x40);
                                        if (*(u16 *)(otherrow+0x38) & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1)) {
                                            if (func_ov002_021b3434(player,slot,other,index)) disabled=1;
                                        }
                                    }
                                    break;
                                case 0x172e:
                                    if (other!=player) {
                                        u32 flags=*(u32 *)(otherrow+0x40);
                                        if (*(u16 *)(otherrow+0x38) & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1)) {
                                            if (func_ov002_021b3434(player,slot,other,index)) disabled=1;
                                        }
                                    }
                                    break;
                                case 0x1a1d:
                                    if (*(u32 *)(otherrow+0x3c)==0x1a2f) {
                                        u32 flags=*(u32 *)(otherrow+0x40);
                                        if (*(u16 *)(otherrow+0x38) & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1)) {
                                            if (func_ov002_021b3434(player,slot,other,index)) disabled=1;
                                        }
                                    }
                                    break;
                                }
                                if (has && othercard->id && Ov002_GetSlotType(other,index)==7) {
                                    if (func_ov002_021b3434(player,slot,other,index)) disabled=1;
                                }
                            }
                        }
                    }
                }
                if ((*(u32 *)(row+0x40)>>7)&1) disabled=1;
            }
            if (disabled != ((*(u32 *)(row+0x40)>>6)&1)) {
                Ov002_SetSlotEffectsDisabled(player,slot,disabled);
                changed=1;
            }
        }
    }
    return changed;
}





