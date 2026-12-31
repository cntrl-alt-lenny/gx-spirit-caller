#include "game/ov002_decision_cards.h"
#include "game/card_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* Whether the monster in the slot inflicts piercing battle damage. */
int Ov002_HasPiercingDamage(int player, int slot) {
    int id = Ov002_GetSlotCardIdBeforeAliases(player, slot);
    int trapImmune;
    if (((SLOT(player, slot).flags >> 6) & 1) == 0) {
        switch (id) {
        case AIRKNIGHT_PARSHATH:
        case MAD_SWORD_BEAST:
        case SPEAR_DRAGON:
        case GRAVEKEEPER_S_SPEAR_SOLDIER:
        case GYAKU_GIRE_PANDA:
        case 0x168b:
        case 0x16ff:
        case 0x1728:
        case 0x1835:
        case ANCIENT_GEAR_GOLEM:
        case CYBER_END_DRAGON:
        case ELEMENTAL_HERO_BLADEDGE:
        case 0x1991:
        case 0x19c9:
        case 0x1a21:
        case SUPER_VEHICROID_JUMBO_DRILL:
        case 0x1aab:
        case CYBERDARK_HORN:
        case 0x1b2b:
            return 1;
        case EXARION_UNIVERSE:
        case 0x196b:
        case 0x196c:
        case 0x196d:
        case 0x196e:
            if (Ov002_SlotHasEffect(player, slot, id) != 0) {
                return 1;
            }
            break;
        case 0x1a1d:
            if (SLOT(player, slot).counter == 0x191c) {
                return 1;
            }
            break;
        }
    }
    if (Ov002_SlotHasEffect(player, slot, H_HEATED_HEART) != 0) {
        return 1;
    }
    trapImmune = Ov002_GetTrapImmunityMask(player, slot) & 1;
    if (trapImmune <= 0) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, METEORAIN) != 0) {
            return 1;
        }
    }
    switch (Ov002_GetSlotType(player, slot)) {
    case 11:
    case 12:
    case 16:
        if (Ov002_CountActiveCardsOf(player, ENRAGED_BATTLE_OX, -1) != 0) {
            return 1;
        }
        break;
    case 1:
        if (trapImmune <= 0) {
            if (Ov002_CountActiveCardsOf(player, DRAGONS_RAGE, -1) != 0) {
                return 1;
            }
        }
        break;
    }
    if ((Ov002_GetSpellImmunityMask(player, slot) & 1) <= 0) {
        if (id == GAIA_THE_DRAGON_CHAMPION || id == GAIA_THE_FIERCE_KNIGHT ||
            id == SWIFT_GAIA_THE_FIERCE_KNIGHT) {
            if (Ov002_CountActiveCardsOf(player, SPIRAL_SPEAR_STRIKE, -1) != 0) {
                return 1;
            }
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, FAIRY_METEOR_CRUSH, player) != 0) {
            return 1;
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, BIG_BANG_SHOT, player) != 0) {
            return 1;
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, CYCLON_LASER, player) != 0) {
            return 1;
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, 0x15ce, player) != 0) {
            return 1;
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, KOITSU, player) != 0) {
            return 1;
        }
    }
    return 0;
}
