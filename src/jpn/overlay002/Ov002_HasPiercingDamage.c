#include "game/card_ids.h"
#include "../game/ov002_field.h"

extern int Ov002_GetSlotCardIdBeforeAliases(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId,
        int sourcePlayer);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);

/* Whether the monster in the slot inflicts piercing battle damage. */
int Ov002_HasPiercingDamage(int player, int slot) {
    int id = Ov002_GetSlotCardIdBeforeAliases(player, slot);
    int trapImmune;
    if (((SLOT(player, slot).flags >> 6) & 1) == 0) {
        switch (id) {
        case AIRKNIGHT_PARSHATH: case 0x1416: case SPEAR_DRAGON: case 0x1588:
        case 0x1651: case 0x168b: case 0x16ff: case 0x1728:
        case 0x1835: case ANCIENT_GEAR_GOLEM: case 0x18fd: case 0x194d:
        case 0x1991: case 0x19c9: case 0x1a21: case 0x1a53:
        case 0x1aab: case CYBERDARK_HORN: case 0x1b2b:
            return 1;
        case 0x154c: case 0x196b: case 0x196c: case 0x196d: case 0x196e:
            if (Ov002_SlotHasEffect(player, slot, id) != 0) return 1;
            break;
        case 0x1a1d:
            if (SLOT(player, slot).counter == 0x191c) return 1;
            break;
        }
    }
    if (Ov002_SlotHasEffect(player, slot, 0x1a0f) != 0) return 1;
    trapImmune = Ov002_GetTrapImmunityMask(player, slot) & 1;
    if (trapImmune <= 0) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x15f2) != 0) return 1;
    }
    switch (Ov002_GetSlotType(player, slot)) {
    case 11: case 12: case 16:
        if (Ov002_CountActiveCardsOf(player, 0x16fc, -1) != 0) return 1;
        break;
    case 1:
        if (trapImmune <= 0) {
            if (Ov002_CountActiveCardsOf(player, 0x14e3, -1) != 0) return 1;
        }
        break;
    }
    if ((Ov002_GetSpellImmunityMask(player, slot) & 1) <= 0) {
        if (id == GAIA_THE_DRAGON_CHAMPION || id == 0xfcc || id == SWIFT_GAIA_THE_FIERCE_KNIGHT) {
            if (Ov002_CountActiveCardsOf(player, SPIRAL_SPEAR_STRIKE, -1) != 0) return 1;
        }
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, 0x1408, player) != 0) return 1;
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, 0x1625, player) != 0) return 1;
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, 0x1496, player) != 0) return 1;
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, 0x15ce, player) != 0) return 1;
        if (Ov002_CountEffectiveLinksFromPlayer(player, slot, KOITSU, player) != 0) return 1;
    }
    return 0;
}
