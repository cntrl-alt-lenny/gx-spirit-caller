#include "../game/ov002_values.h"
#include "game/ov002_ai_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_core.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsGravekeeper(int id);
extern int Card_IsInNeosGroup(int card);
u32 Ov002_GetFieldSpellStatChanges(Ov002CardStats *card, int side, int index, int other, int slot) {
    int id = gOv002_Duel.players[side & 1].slots[index].card.id;
    int attack = 0;
    int defense = 0;
    if ((card->mask24 & ((other != side) + 1)) > 0) {
        return 0;
    }
    switch (id) {
    case CHORUS_OF_SANCTUARY:
        if (gOv002_Duel.players[other & 1].slots[slot].value != 0) {
            defense += 500;
        }
        break;
    case FOREST:
    case WASTELAND:
    case MOUNTAIN:
    case SOGEN:
    case UMI:
    case YAMI: {
        int kind = card->kind;
        if (kind != 0 && kind <= 20) {
            int value = gOv002_FieldSpellTypeModifiers[id - FOREST][kind];
            attack += value;
            defense += value;
        }
        break;
    }
    case HARPIES_HUNTING_GROUND:
        if (card->kind == 16) {
            attack += 200;
            defense += 200;
        }
        break;
    case JURASSIC_WORLD:
        if (card->kind == 9) {
            attack += 300;
            defense += 300;
        }
        break;
    case GAIA_POWER:
        if (card->flags & 0x20) {
            attack += 500;
            defense -= 400;
        }
        break;
    case UMIIRUKA:
        if (card->flags & 8) {
            attack += 500;
            defense -= 400;
        }
        break;
    case MOLTEN_DESTRUCTION:
        if (card->flags & 0x10) {
            attack += 500;
            defense -= 400;
        }
        break;
    case RISING_AIR_CURRENT:
        if (card->flags & 0x40) {
            attack += 500;
            defense -= 400;
        }
        break;
    case LUMINOUS_SPARK:
        if (card->flags & 2) {
            attack += 500;
            defense -= 400;
        }
        break;
    case MYSTIC_PLASMA_ZONE:
        if (card->flags & 4) {
            attack += 500;
            defense -= 400;
        }
        break;
    case A_LEGENDARY_OCEAN:
        if (card->flags & 8) {
            attack += 200;
            defense += 200;
        }
        break;
    case NECROVALLEY:
        if (Card_IsGravekeeper(Ov002_GetSlotCardId(other, slot)) != 0) {
            attack += 500;
            defense += 500;
        }
        break;
    case NEO_SPACE:
        if (Ov002_GetSlotCardId(other, slot) == ELEMENTAL_HERO_NEOS ||
            Card_IsInNeosGroup(gOv002_Duel.players[other & 1].slots[slot].card.id) != 0) {
            attack += 500;
        }
        break;
    }
    return (u16)attack | ((u16)defense << 16);
}
