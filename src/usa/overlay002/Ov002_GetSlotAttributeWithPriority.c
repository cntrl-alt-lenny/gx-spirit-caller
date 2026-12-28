#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"
#include "game/ov002_extra_cards.h"

enum { ATTR_WATER = 3, ATTR_EARTH = 5 };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);

/* The attribute of a card on the field. Of the DNA Transplant and Scroll of Bewitchment cards that
 * change it, the one placed last (the highest serial) wins, and *serialOut receives its serial, or 0.
 * Other effects can still replace the attribute and leave the serial as it is. */
int Ov002_GetSlotAttributeWithPriority(int player, int slot, int *serialOut) {
    int serial;
    int attribute;
    int id;
    int i, side;
    int sourcePlayer;
    char *source;
    Ov002Slot *backRow;
    char *cursor;
    int immune;
    int index;
    int spellImmunity, trapImmunity;
    int row, entry;                 /* offsets of the player and of the slot */

    row = PLAYER_OFFSET(player);
    entry = SLOT_OFFSET(slot);
    id = ((Ov002Player *)((char *)&DUEL + row))->slots[slot].card.id;
    serial = 0;
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (serialOut) {
        *serialOut = 0;
    }
    if (!id) {
        return 0;
    }
    attribute = Card_GetAttribute(id);
    if (slot >= FIRST_BACK_ROW) {
        return attribute;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + entry) == 0) {
        return attribute;
    }
    if (id == 0x19ed) {
        int equipped = Ov002_GetEquippedSlot(player, slot);
        if (equipped != NO_LINK) {
            return Ov002_GetSlotAttributeWithPriority((u8)equipped, (u8)((u16)equipped >> 8), 0);
        }
    }
    for (side = 0; side < 2; side++) {
        backRow = &SLOT(side, FIRST_BACK_ROW);
        cursor = ROW_BYTES(side) + SLOT_OFFSET(FIRST_BACK_ROW);
        i = FIRST_BACK_ROW;
        immune = trapImmunity & ((player != side) + 1);
        for (; i < FIELD_SLOT; i++) {
            if (immune <= 0 && backRow->card.id == DNA_TRANSPLANT &&
                    EFFECT_ACTIVE(CURSOR_SLOT(cursor).active, CURSOR_SLOT(cursor).flags) &&
                    CURSOR_SLOT(cursor).serial > serial) {
                if (CURSOR_SLOT(cursor).counter) {
                    serial = CURSOR_SLOT(cursor).serial;
                    attribute = CURSOR_SLOT(cursor).counter;
                }
            }
            backRow++;
            cursor += sizeof(Ov002Slot);
        }
    }
    index = *(u16 *)(gOv002_SlotEffectChains + row + entry);
    if (index) {
        char *own = (char *)((u32)&DUEL + row) + entry;
        do {
            Ov002Node *node = &gOv002_Duel_EffectNodes[index];
            int pair = node->pair;
            int kind = node->kind;
            sourcePlayer = (u8)pair;
            int sourceSlot = (u8)(pair >> 8);

            index = node->next;
            switch (kind) {
            case 3:
                switch (pair) {
                case 0x183b:
                    if (node->value >= serial) {
                        attribute = CURSOR_SLOT(own).counter;
                    }
                    break;
                }
                break;
            case 5:
                switch (pair) {
                case 0x1602:
                case 0x1608:
                    if (serial == 0) {
                        attribute = node->value & 15;
                        index = gOv002_Duel_EffectNodes[gOv002_Duel_EffectNodes[index].next].next;
                    }
                    break;
                case EMBODIMENT_OF_APOPHIS:
                    if (serial == 0) {
                        switch (id) {
                        case EMBODIMENT_OF_APOPHIS:
                        case STRONGHOLD_THE_MOVING_FORTRESS:
                        case 0x1aca:
                            attribute = ATTR_EARTH;
                            break;
                        case METAL_REFLECT_SLIME:
                            attribute = ATTR_WATER;
                            break;
                        case 0x172f:
                            attribute = ATTR_DARK;
                            break;
                        }
                    }
                    break;
                }
                break;
            case FIRST_ATTACHMENT_KIND:
                source = ROW_BYTES(sourcePlayer) + SLOT_OFFSET(sourceSlot);
                {
                    int sourceId = CURSOR_SLOT(source).card.id;
                    if (sourceId &&
                            EFFECT_ACTIVE(CURSOR_SLOT(source).active, CURSOR_SLOT(source).flags) &&
                            CURSOR_SLOT(source).serial > serial) {
                        switch (Card_GetType(sourceId)) {
                        case CARD_TYPE_TRAP:
                            if ((trapImmunity & ((player != sourcePlayer) + 1)) <= 0) {
                                break;
                            }
                            continue;
                        default:
                            if ((spellImmunity & ((player != sourcePlayer) + 1)) > 0) {
                                continue;
                            }
                            break;
                        }
                        if (sourceId == SCROLL_OF_BEWITCHMENT && CURSOR_SLOT(source).counter) {
                            serial = CURSOR_SLOT(source).serial;
                            attribute = CURSOR_SLOT(source).counter;
                        }
                    }
                }
                break;
            }
        } while (index);
    }
    if (serialOut) {
        *serialOut = serial;
    }
    return attribute;
}
