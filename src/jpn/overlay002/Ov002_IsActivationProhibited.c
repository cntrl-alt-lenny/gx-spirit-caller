#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_ai_event.h"

/* Names that the headers included here do not have. */
enum {
    COLD_WAVE = 0x1407,
    ROYAL_COMMAND = 0x148e,
    SPELL_CANCELLER = 0x15da,
    FAIRY_OF_THE_SPRING = 0x1664,
    ANCIENT_GEAR_DRILL = 0x19ae
};
enum { ICON_QUICK_PLAY = 5 };
enum { FLIP_EFFECT = 1 };

/* What Ov002_GetEffectDrawSides says. */
enum { OWN_SIDE_DRAWS = 1, OTHER_SIDE_DRAWS = 2 };

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_GetFlipKind(int id);
extern int IsValue12D3Or147E(int card);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_BattleSlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_GetEffectDrawSides(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveMonstersIncludingBattle(int id);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GetDiscardCostCount(Ov002Effect *effect);

/* Whether an effect in force forbids to use this one. PLAYER_EFFECTS of player 0 also holds the effects
 * that count for both players. The empty branches keep the original order of the jumps. */
int Ov002_IsActivationProhibited(Ov002Effect *effect) {
    int side = effect->player ^ effect->swapPlayer;
    int drawSides;
    int player;
    int slot;
    u32 i;

    if (effect->slot <= LAST_MONSTER_SLOT) {
        if (Ov002_IsSlotProhibited(effect->player, effect->slot) == 0) {
        } else {
            goto reject;
        }
    } else {
        if (Ov002_IsCardProhibited(effect->id, effect->copy)) {
            goto reject;
        }
    }
    if (!Card_IsMonster(effect->id) ||
            (effect->slot >= FIRST_BACK_ROW && effect->slot <= FIELD_SLOT)) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, COLD_WAVE)) {
            goto reject;
        }
        if (effect->slot <= FIELD_SLOT) {
            if (Ov002_SlotHasEffect(effect->player, effect->slot, ANCIENT_GEAR_DRILL)) {
                goto reject;
            }
        }
    }
    if (IsValue12D3Or147E(effect->id)) {
        return 0;
    }
    if (effect->slot <= LAST_MONSTER_SLOT) {
        /* A card that is out in a battle has a high halfword that is not 0. */
        u32 location = Ov002_FindCard(effect->copy);
        if ((u16)(location >> 16)) {
            if (Ov002_BattleSlotHasEffect((u8)location, (u8)((u16)location >> 8),
                    LEVEL_MODULATION) == 0) {
            } else {
                goto reject;
            }
        } else {
            if (Ov002_SlotHasEffect((u8)location, (u8)((u16)location >> 8), LEVEL_MODULATION)) {
                goto reject;
            }
        }
    }
    if (Ov002_SlotHasEffectValue(DUEL.turnPlayer, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION,
            effect->copy)) {
        goto reject;
    }
    if (Card_GetFlipKind(effect->id) == FLIP_EFFECT) {
        if (Ov002_CountActiveCards(ROYAL_COMMAND)) {
            goto reject;
        }
    }
    if (Ov002_CountActiveMonstersIncludingBattle(0x168a)) {
        if (Ov002_GetDiscardCostCount(effect)) {
            goto reject;
        }
    }
    if (!Card_IsMonster(effect->id) ||
            (effect->slot >= FIRST_BACK_ROW && effect->slot <= FIELD_SLOT)) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x1684)) {
            goto reject;
        }
        if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2) == 0) {
        } else {
            goto reject;
        }
    } else {
        if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1)) {
            goto reject;
        }
    }
    if (effect->category == 0 || effect->category == 3) {
        drawSides = Ov002_GetEffectDrawSides(effect->id);
        if (DUEL.phase != DRAW_PHASE) {
            if (drawSides & OWN_SIDE_DRAWS) {
                if (Ov002_CountActiveCardsOf(1 - side, PROTECTOR_OF_THE_SANCTUARY, -1)) {
                    goto reject;
                }
            }
            if (drawSides & OTHER_SIDE_DRAWS) {
                if (Ov002_CountActiveCardsOf(side, PROTECTOR_OF_THE_SANCTUARY, -1) == 0) {
                } else {
                    goto reject;
                }
            }
        } else {
            if (Ov002_SlotHasCurrentTurnEffectValue(DUEL.turnPlayer, PLAYER_EFFECTS, PENALTY_GAME,
                    0)) {
                if (drawSides & OWN_SIDE_DRAWS) {
                    if (side == DUEL.turnPlayer) {
                        goto reject;
                    }
                }
                if (drawSides & OTHER_SIDE_DRAWS) {
                    if (side != DUEL.turnPlayer) {
                        goto reject;
                    }
                }
            }
        }
    }
    if (effect->slot <= FIELD_SLOT || effect->category == 0) {
        if (Card_GetType(effect->id) == CARD_TYPE_TRAP) {
            /* 0x1296 stops Traps, unless it is on this player's side and 0x12d3 is linked to it. */
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_IsCardActiveAt(player, slot, 0x1296)) {
                        if (player != effect->player) {
                            goto reject;
                        }
                        if (!Ov002_CountEnabledSlotLinksById(player, slot, 0x12d3)) {
                            goto reject;
                        }
                    }
                }
            }
            if (Ov002_CountActiveCards(0x1760)) {
                goto reject;
            }
            if (Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, TRIANGLE_ECSTASY_SPARK) ==
                    0) {
            } else {
                goto reject;
            }
        } else {
            if (!Card_IsMonster(effect->id)) {
                if (effect->slot >= FIRST_BACK_ROW || effect->category == 0) {
                    if (Ov002_CountActiveCards(SPELL_CANCELLER)) {
                        goto reject;
                    }
                    if (Ov002_CountActiveCards(0x1765)) {
                        goto reject;
                    }
                }
            }
        }
    }
    if (effect->category == 0 && !Card_IsMonster(effect->id)) {
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, EFFECT_KEY_ANCIENT_GEAR)) {
            /* The value is the copy of the Ancient Gear monster that attacked: it must still be on the
             * field. */
            u16 location = Ov002_FindCard(Ov002_GetSlotEffectValue(effect->player, PLAYER_EFFECTS,
                    EFFECT_KEY_ANCIENT_GEAR));
            if ((u8)(location >> 8) <= FIELD_SLOT) {
                goto reject;
            }
        }
        if (Ov002_SlotHasEffectValue(effect->player, PLAYER_EFFECTS, PENALTY_GAME, 1)) {
            goto reject;
        }
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x1a2a)) {
            goto reject;
        }
    }
    if (effect->category == 0 && Card_GetType(effect->id) == CARD_TYPE_SPELL) {
        if (Ov002_CountEnabledSlotLinksById(effect->player, effect->slot, ANTI_SPELL_FRAGRANCE)) {
            goto reject;
        }
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, 0x13bd)) {
            goto reject;
        }
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1910, -1)) {
                goto reject;
            }
        }
        if (Card_GetIcon(effect->id) == ICON_QUICK_PLAY) {
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1722, -1)) {
                goto reject;
            }
        }
        if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, LINEAR_ACCELERATOR_CANNON)) {
            goto reject;
        }
    }
    if (effect->category == 0 && Card_GetType(effect->id) == CARD_TYPE_TRAP) {
        for (i = 0; i < EFFECTS.eventCount; i++) {
            if (EFFECTS.events[i] == EVENT_NORMAL_SUMMON) {
                /* No Trap in reply to the Normal Summon of one of these. */
                switch (DUEL.records[gOv002_Chain_EventDetails[i].copy].id) {
                case 0x182f:
                case 0x1830:
                case 0x1831:
                case 0x1832:
                    goto reject;
                }
            }
        }
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x188e)) {
            goto reject;
        }
        if (DUEL.phase == BATTLE_PHASE) {
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1833, -1)) {
                goto reject;
            }
            if (Ov002_CountActiveCardsOf(1 - effect->player, 0x1834, -1)) {
                goto reject;
            }
            if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x19bb)) {
                goto reject;
            }
        }
    }
    if (effect->category == 0 && effect->slot <= FIELD_SLOT) {
        if (Ov002_CountEnabledSlotLinksById(effect->player, effect->slot, XING_ZHEN_HU)) {
            goto reject;
        }
    }
    if ((effect->category == 0 || effect->category == OFF_FIELD_TRIGGER) &&
            !Card_IsMonster(effect->id)) {
        if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, FAIRY_OF_THE_SPRING, effect->copy)) {
            goto reject;
        }
        if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, CURSED_SEAL_OF_THE_FORBIDDEN_SPELL,
                effect->id)) {
            goto reject;
        }
    }
    return 0;
reject:
    if (side == DUEL_INFO.localPlayer) {
        DUEL.unk1d80 = 20;
    }
    return 1;
}
