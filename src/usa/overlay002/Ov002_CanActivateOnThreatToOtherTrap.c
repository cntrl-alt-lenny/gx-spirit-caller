#include "../game/ov002_effect_steps.h"

enum { HEAVY_STORM = 0x131b };

extern u32 Card_GetType(int id);
extern int Ov002_CanPlaySetSlotById(int side, int slot, int id);

/* Check the first target, both targets or the activating player's Spell and Trap zones,
 * skipping the source slot in the full scan. */
int Ov002_CanActivateOnThreatToOtherTrap(Ov002Effect *effect, Ov002Effect *previous) {
    int location;
    int player, slot;
    u16 id;
    int i;

    if (previous == 0) {
        return 0;
    }
    if ((previous->player ^ previous->swapPlayer) == effect->player) {
        return 0;
    }
    switch (previous->id) {
    case REAPER_OF_THE_CARDS:
    case TRAP_MASTER:
    case REMOVE_TRAP:
    case MYSTICAL_SPACE_TYPHOON:
    case GUST:
    case DRIVING_SNOW:
    case NOBLEMAN_OF_EXTERMINATION:
    case 0x16b8: {
        location = Ov002_GetTargetSlot(previous, 0);
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        id = SLOT(player, slot).card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        return Card_GetType(id) == CARD_TYPE_TRAP;
    }
    case 0x149b: {
        location = Ov002_GetTargetSlot(previous, 0);
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        id = SLOT(player, slot).card.id;
        if (id == 0) {
            return 0;
        }
        if (player == effect->player && slot == effect->slot) {
            return 0;
        }
        if (Card_GetType(id) == CARD_TYPE_TRAP) {
            return 1;
        }
        Ov002_CanPlaySetSlotById(player, slot, id);
        return 0;
    }
    case GREENKAPPA: {
        for (i = 0; i < 2; i++) {
            location = Ov002_GetTargetSlot(previous, i);
            player = (u8)location;
            slot = (u8)((u16)location >> 8);
            id = SLOT(player, slot).card.id;
            if (id != 0 && !(player == effect->player && slot == effect->slot)) {
                if (Card_GetType(id) == CARD_TYPE_TRAP) {
                    return 1;
                }
            }
        }
        return 0;
    }
    case HARPIES_FEATHER_DUSTER:
    case HEAVY_STORM:
    case 0x131c:
    case 0x1321: {
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            id = SLOT(effect->player, i).card.id;
            if (id != 0 && i != effect->slot) {
                if (Card_GetType(id) == CARD_TYPE_TRAP) {
                    return 1;
                }
            }
        }
        return 0;
    }
    }
    return 0;
}
