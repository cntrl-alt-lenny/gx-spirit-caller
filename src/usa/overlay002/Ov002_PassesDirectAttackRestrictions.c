#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_PassesDirectAttackRestrictions(int player, int slot) {
    int state = Ov002_GetTrapImmunityMask(player,slot);
    unsigned int v = gOv002_Duel.players[player & 1].slots[slot].flags;
    unsigned int h = gOv002_Duel.players[player & 1].slots[slot].active;
    if ((h & ~((v >> 6) & 1)) & ~(((v >> 1) | (v >> 2)) & 1)) {
        switch (Ov002_GetSlotCardId(player,slot)) {
        case ZOMBYRA_THE_DARK: return 0;
        case ASURA_PRIEST: case 0x1644: case ELEMENTAL_HERO_WILDEDGE: case CHIMERATECH_OVERDRAGON:
            if ((gOv002_Duel.players[player & 1].slots[slot].flags >> 22) & 1) {
                return 0;
            }
            if (Ov002_GetSlotEffectValue(player,slot,EFFECT_KEY_MULTI_ATTACK) != -1) {
                return 0;
            }
            break;
        case MANGA_RYU_RAN: case TOON_MERMAID: case TOON_SUMMONED_SKULL: case BLUE_EYES_TOON_DRAGON:
        case TOON_DARK_MAGICIAN_GIRL:
            if (Ov002_HasFaceUpToon(1-player) != 0) {
                return 0;
            }
            break;
        case ULTIMATE_TYRANNO:
            if (gOv002_Duel.players[player & 1].slots[slot].counter != 0) {
                if (Ov002_GetSlotEffectValue(player,slot,EFFECT_KEY_MULTI_ATTACK) == 1) {
                    return 0;
                }
            }
            break;
        }
    }
    if (Ov002_SlotHasEffect(player,PLAYER_EFFECTS,DIFFUSION_WAVE_MOTION) != 0) {
        if (Ov002_GetSlotEffectValue(1-player,PLAYER_EFFECTS,DIFFUSION_WAVE_MOTION) != -1) {
            return 0;
        }
    }
    if ((state & 2) <= 0) {
        int i;
        Ov002Slot *s;
        int other = 1-player;
        s = gOv002_Duel.players[other & 1].slots;
        for (i=0; i<=4; i++,s++) {
            if (s->card.id != 0) {
                if (Ov002_SlotHasEffect(other,i,TAUNT) != 0) {
                    return 0;
                }
            }
        }
    }
    if (Ov002_SlotHasEffect(player,slot,MAGICAL_SCIENTIST) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player,slot,UNION_ATTACK) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player,PLAYER_EFFECTS,STAUNCH_DEFENDER) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player,PLAYER_EFFECTS,FEATHER_SHOT) == 0;
}
