#include "game/ov002_effect_cards.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_ai_event.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"

enum { ICON_QUICK_PLAY = 5 };
enum { FLIP_EFFECT = 1 };

/* What Ov002_GetEffectDrawSides says. */
enum { OWN_SIDE_DRAWS = 1, OTHER_SIDE_DRAWS = 2 };

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern int Card_GetFlipKind(int id);
extern int Card_IsNegationException12D3Or147E(int card);

/* Player 0 also holds effects that restrict both players.
 * The empty branches preserve the order of the checks. */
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
        if (effect->slot <= FIELD_SLOT &&
                Ov002_SlotHasEffect(effect->player, effect->slot, ANCIENT_GEAR_DRILL)) {
            goto reject;
        }
    }
    if (Card_IsNegationException12D3Or147E(effect->id)) {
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
    if (Card_GetFlipKind(effect->id) == FLIP_EFFECT && Ov002_CountActiveCards(ROYAL_COMMAND)) {
        goto reject;
    }
    if (Ov002_CountActiveMonstersIncludingBattle(0x168a) && Ov002_GetDiscardCostCount(effect)) {
        goto reject;
    }
    if (!Card_IsMonster(effect->id) ||
            (effect->slot >= FIRST_BACK_ROW && effect->slot <= FIELD_SLOT)) {
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, SASUKE_SAMURAI_2)) {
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
            if (drawSides & OWN_SIDE_DRAWS &&
                    Ov002_CountActiveCardsOf(1 - side, PROTECTOR_OF_THE_SANCTUARY, -1)) {
                goto reject;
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
                if (drawSides & OWN_SIDE_DRAWS &&
                        side == DUEL.turnPlayer) {
                    goto reject;
                }
                if (drawSides & OTHER_SIDE_DRAWS &&
                        side != DUEL.turnPlayer) {
                    goto reject;
                }
            }
        }
    }
    if (effect->slot <= FIELD_SLOT || effect->category == 0) {
        if (Card_GetType(effect->id) == CARD_TYPE_TRAP) {
            /* Jinzo stops Traps unless this player's Jinzo is linked to Amplifier. */
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_IsCardActiveAt(player, slot, JINZO)) {
                        if (player != effect->player) {
                            goto reject;
                        }
                        if (!Ov002_CountEnabledSlotLinksById(player, slot, AMPLIFIER)) {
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
            /* The attacking Ancient Gear copy must still be on the field. */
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
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0 &&
                Ov002_CountActiveCardsOf(1 - effect->player, 0x1910, -1)) {
            goto reject;
        }
        if (Card_GetIcon(effect->id) == ICON_QUICK_PLAY &&
                Ov002_CountActiveCardsOf(1 - effect->player, 0x1722, -1)) {
            goto reject;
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
        if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, FORCED_CEASEFIRE)) {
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
    if (effect->category == 0 && effect->slot <= FIELD_SLOT &&
            Ov002_CountEnabledSlotLinksById(effect->player, effect->slot, XING_ZHEN_HU)) {
        goto reject;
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
        DUEL.actionBlockReason = 20;
    }
    return 1;
}
