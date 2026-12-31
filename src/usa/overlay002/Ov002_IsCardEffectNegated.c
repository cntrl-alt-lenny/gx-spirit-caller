#include "../game/ov002_card_word.h"
#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned short u16;

extern unsigned int Card_GetType(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
int Ov002_IsCardEffectNegated(Ov002Effect *self) {
    unsigned int loc;
    int flags;
    if (Card_IsMonster(self->id) && Card_IsEffectMonster(self->id)) {
        loc = Ov002_FindCard(self->copy);
        if (Card_GetFlipKind(self->id) == 1) {
            if (Ov002_CountActiveCards(ROYAL_COMMAND)) {
                return 1;
            }
            if (Ov002_CountActiveCards(FIEND_SKULL_DRAGON)) {
                return 1;
            }
            if ((unsigned char)((u16)loc >> 8) <= 4 && self->category == 1) {
                int extra = (u16)(loc >> 16);
                if ((u16)extra) {
                    if (Ov002_BattleSlotHasEffect(self->player,self->slot,0x1433)) {
                        return 1;
                    }
                }
                if (!(u16)extra) {
                    if (Ov002_SlotHasEffect(self->player,self->slot,0x1433)) {
                        return 1;
                    }
                }
            }
        }
        if (self->category != 2 && (unsigned char)((u16)loc >> 8) <= 4) {
            int extra = (u16)(loc >> 16);
            int kind = (unsigned char)((u16)loc >> 8);
            int argextra = (u16)extra;
            int player = (unsigned char)loc;
            if (Ov002_IsCardVisible(player,kind,argextra)) {
                if (Ov002_CountActiveCards(SKILL_DRAIN)) {
                    return 1;
                }
                if (Ov002_SlotHasEffect(0,PLAYER_EFFECTS,GORGON_S_EYE)) {
                    if (Ov002_GetBattlePositionAt(player,kind,argextra)) {
                        return 1;
                    }
                }
                if ((u16)extra) {
                    if (Ov002_BattleSlotHasEffect(player,kind,LEVEL_MODULATION)) {
                        return 1;
                    }
                    if (Ov002_CountEnabledBattleLinksById(player,kind,FOSSIL_EXCAVATION)) {
                        return 1;
                    }
                    if (Ov002_CountBattleLinksById(player,kind,0x1a6d)) {
                        return 1;
                    }
                } else {
                    if (Ov002_SlotHasEffect(player,kind,LEVEL_MODULATION)) {
                        return 1;
                    }
                    if (Ov002_CountEnabledSlotLinksById(player,kind,FOSSIL_EXCAVATION)) {
                        return 1;
                    }
                    if (Ov002_CountSlotLinksById(player,kind,0x1a6d)) {
                        return 1;
                    }
                }
            }
        }
        if (self->slot <= 4 || self->slot > 10) {
            if (Ov002_SlotHasEffectValue(self->player,PLAYER_EFFECTS,JUDGMENT_OF_PHARAOH,1)) {
                return 1;
            }
        }
        if (loc != 0x1000) {
            if (((Ov002CardWord *)Ov002_GetCardWord((unsigned char)loc,(unsigned char)((u16)loc >> 8),(u16)(loc >> 16)))->used) {
                return 1;
            }
        }
    } else {
        if (Card_GetType(self->id) == 0x17) {
            unsigned int other = Ov002_FindCard(self->copy);
            if (other != 0x1000) {
                if (((Ov002CardWord *)Ov002_GetCardWord((unsigned char)other,(unsigned char)((u16)other >> 8),(u16)(other >> 16)))->used) {
                    return 1;
                }
            }
        }
    }
    if (self->slot <= 10) {
        if (Ov002_CountMonstersIncludingBattle(self->player) == 3) {
            if (Ov002_CountActiveCardsOf(1-self->player,CYBER_BLADER,-1)) {
                return 1;
            }
        }
    }
    if (!Card_IsMonster(self->id)) {
        if (Ov002_SlotHasEffectValue(self->player,PLAYER_EFFECTS,JUDGMENT_OF_PHARAOH,2)) {
            return 1;
        }
    }
    if ((self->slot >= 5 && self->slot <= 10) || self->category == 0) {
        if (Ov002_IsCardNegatedByField(self->player,self->id)) {
            return 1;
        }
    }
    if (Ov002_CountActiveCards(NECROVALLEY) && self->id != RITE_OF_SPIRIT) {
        flags = Ov002_GetGraveEffectSides(self);
        if (flags & 1) {
            if (!Ov002_CountActiveCardsOf(self->player,0x158b,-1)) {
                return 1;
            }
        }
        if (flags & 2) {
            if (!Ov002_CountActiveCardsOf(1-self->player,0x158b,-1)) {
                return 1;
            }
        }
    }
    if (self->category == 2 && self->slot == 14) {
        if (Ov002_CountActiveCards(0x17b9)) {
            return 1;
        }
    }
    return 0;
}

