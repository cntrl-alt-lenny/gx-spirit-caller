#include "game/ov002_ai_cards.h"
#include "../game/ov002_battle.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect_steps.h"

/* Its header, ov002_decision_cards.h, cannot be included beside ov002_effect_cards.h. */
#define TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE 0x1661

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_CountOccupiedAttachments(int player, int targetSlot);
extern int Ov002_CountInGrave(int side, u32 id);

/* Whether the monster in the slot has attacked and may not attack again this turn. */
int Ov002_HasNoAttacksLeft(int player, int slot) {
    /* The two shifted bits are SLOT_ATTACK_USED and SLOT_SECOND_ATTACK_USED. */
    if (((SLOT(player, slot).flags >> 22) & 1) == 0) {
        return 0;
    }
    /* Effects that give a second attack. */
    if (((SLOT(player, slot).flags >> 23) & 1) == 0) {
        if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags)) {
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x174f:
                if (Ov002_IsFieldSpell(UMI) == 0) {
                    break;
                }
                /* fall through */
            case 0x1411:
            case 0x170a:
            case 0x1723:
            case 0x18b9:
            case CYBER_TWIN_DRAGON:
            case 0x1a62:
                return 0;
            case 0x14dc:
            case 0x1aec:
            case 0x1aed:
                if (Ov002_SlotHasEffect(player, slot, Ov002_GetSlotCardId(player, slot))) {
                    return 0;
                }
                break;
            case TYRANT_DRAGON:
                if (Ov002_CountMonsters(1 - player)) {
                    return 0;
                }
                break;
            case HELIOS_TRIS_MEGISTUS:
                if (Ov002_CountMonsters(1 - player)) {
                    if (BATTLE.packed == COPY(SLOT(player, slot).card)) {
                        return 0;
                    }
                }
                break;
            }
        }
        if (Ov002_SlotHasEffectKind(player, slot, EFFECT_KEY_EXTRA_ATTACK, 4)) {
            return 0;
        }
        if (Ov002_CountEffectiveSlotLinksById(player, slot, TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE)) {
            return 0;
        }
        if (Ov002_SlotHasEffect(player, slot, DOUBLE_ATTACK)) {
            return 0;
        }
        if (Ov002_SlotHasEffect(player, slot, HERO_HEART)) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION)) {
        return 0;
    }
    if (Ov002_GetSlotCardId(player, slot) == ELEMENTAL_HERO_AVIAN &&
            Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FEATHER_SHOT)) {
        int attacks = Ov002_CountSlotEffects(player, slot, ELEMENTAL_HERO_AVIAN);

        return attacks >= Ov002_GetSlotEffectValue(player, slot, FEATHER_SHOT);
    }
    if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags)) {
        switch (Ov002_GetSlotCardId(player, slot)) {
        case ASURA_PRIEST:
        case 0x1644:
        case ELEMENTAL_HERO_WILDEDGE:
            /* The value says whether the attack had a monster as its target. */
            return Ov002_GetSlotEffectValue(player, slot, EFFECT_KEY_MULTI_ATTACK) == 0;
        case 0x186c: {
            int attacks = Ov002_CountSlotEffects(player, slot, 0x186c);

            return attacks >= Ov002_CountOccupiedAttachments(player, slot) + 1;
        }
        case 0x19c1: {
            int attacks = Ov002_CountSlotEffects(player, slot, 0x19c1);

            return attacks >= Ov002_CountInGrave(player, 0x19c1) + 1;
        }
        case CHIMERATECH_OVERDRAGON:
            if (Ov002_GetSlotEffectValue(player, slot, EFFECT_KEY_MULTI_ATTACK) == 0) {
                return 1;
            }
            return (u32)Ov002_CountSlotEffects(player, slot, CHIMERATECH_OVERDRAGON) >=
                    SLOT(player, slot).counter;
        case ULTIMATE_TYRANNO:
            if (SLOT(player, slot).counter) {
                return 0;
            }
            break;
        }
    }
    return 1;
}
