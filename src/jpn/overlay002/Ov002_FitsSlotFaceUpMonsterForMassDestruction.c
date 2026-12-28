#include "../game/ov002_effect_steps.h"

enum {
    TYPE_FIEND = 3,
    TYPE_ROCK = 6,
    TYPE_MACHINE = 7,
    TYPE_FISH = 8,
    TYPE_INSECT = 10,
    TYPE_WARRIOR = 15,
    TYPE_SPELLCASTER = 18
};

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotAttribute(int player, int slot);
extern int Ov002_CountOccupiedAttachments(int player, int targetSlot);
extern int Ov002_GetSlotDefense(int player, int slot);
extern int Card_IsOjama(int id);
extern int Ov002_SlotHasAttribute(int player, int slot, int attribute);
extern unsigned int Card_GetAttribute(int id);

/* A face-up monster that the effect can destroy and that belongs to the kind this card destroys. */
int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot) {
    int type;
    u16 id;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 0) == 0) {
        return 0;
    }
    type = Ov002_GetSlotType(player, slot);
    id = effect->id;
    switch (id) {
    case NEEDLE_CEILING:
        return 1;
    case ETERNAL_REST:
    case REALLY_ETERNAL_REST:
        return Ov002_CountOccupiedAttachments(player, slot) > 0;
    case BURST_BREATH:
        return Ov002_GetSlotDefense(player, slot) <= effect->targets[0];
    case WARRIOR_ELIMINATION:
        return type == TYPE_WARRIOR;
    case ACID_RAIN:
        return type == TYPE_MACHINE;
    case ERADICATING_AEROSOL:
        return type == TYPE_INSECT;
    case BREATH_OF_LIGHT:
        return type == TYPE_ROCK;
    case ETERNAL_DRAUGHT:
        return type == TYPE_FISH;
    case LAST_DAY_OF_WITCH:
        return type == TYPE_SPELLCASTER;
    case EXILE_OF_THE_WICKED:
        return type == TYPE_FIEND;
    case TRIBE_INFECTING_VIRUS:
        /* The declared type. */
        return type == effect->targets[0];
    case OJAMUSCLE:
        if (Card_IsOjama(Ov002_GetSlotCardId(player, slot)) != 0) {
            if ((u16)((u8)player | ((u8)slot << 8)) != Ov002_GetTargetSlot(effect, 0)) {
                return 1;
            }
        }
        return 0;
    case WEED_OUT:
        if (SLOT(player, slot).battlePosition != 0) {
            return 0;
        }
        return Ov002_GetSlotLevel(player, slot) == 3;
    case 0x197d:
        return Ov002_SlotHasAttribute(player, slot, effect->targets[0]);
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a: {
        /* Every attribute but that of the card itself. */
        int attribute = Ov002_GetSlotAttribute(player, slot);
        return attribute != Card_GetAttribute(id);
    }
    }
    return 0;
}
