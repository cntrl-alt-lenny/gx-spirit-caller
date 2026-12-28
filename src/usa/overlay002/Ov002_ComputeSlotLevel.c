#include "game/ov002_effects.h"
#include "../game/ov002_chain.h"
#include "game/ov002_extra_cards.h"

enum { ATTR_WATER = 3 };

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetCopyEffectValue(int copy, int effectId);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);

/* The Level of the card in a slot. With baseOnly set, only effects that replace the Level count
 * (kind 5, and card 0x19ed, which takes the Level of the monster it is linked to). Else Level
 * Conversion Lab, Cost Down, card 0x15e3 and A Legendary Ocean change it, never below 1. */
int Ov002_ComputeSlotLevel(int player, int slot, int baseOnly) {
    int id, sourceId, slotOffset, nodeIndex, row, source, side, level, spellImmunity, trapImmunity;

    row = PLAYER_OFFSET(player);
    slotOffset = SLOT_OFFSET(slot);
    id = ((Ov002CardWord *)((char *)&DUEL + row + 0x30 + slotOffset))->id;
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (id == 0) {
        return 0;
    }
    level = Card_GetLevel(id);
    if (slot >= MONSTER_SLOTS) {
        return level;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + row + slotOffset) == 0) {
        return level;
    }
    if (id == 0x19ed) {
        int equipped = Ov002_GetEquippedSlot(player, slot);

        if (equipped != NO_LINK) {
            return Ov002_GetSlotLevel((u8)equipped, (u8)((u16)equipped >> 8));
        }
    }
    if (baseOnly == 0) {
        Ov002CardWord *card = (Ov002CardWord *)((char *)((u32)&DUEL + row + 0x30) + slotOffset);
        int copyLevel = Ov002_GetCopyEffectValue(COPY_AT(card), LEVEL_CONVERSION_LAB);

        if (copyLevel > 0) {
            level = copyLevel;
        }
    }
    nodeIndex = *(u16 *)(gOv002_SlotEffectChains + row + slotOffset);
    while (nodeIndex != 0) {
        Ov002Node *node = &gOv002_Duel_EffectNodes[nodeIndex];
        int kind = node->kind;
        int pair = node->pair;
        int sourceSlot;

        source = (u8)pair;
        sourceSlot = (u8)(pair >> 8);
        nodeIndex = node->next;
        switch (kind) {
        case 1:
            if (baseOnly != 0) {
                break;
            }
            switch (pair) {
            case COST_DOWN:
                level -= node->value * 2;
                if (level < 1) {
                    level = 1;
                }
            }
            break;
        case 5:
            switch (pair) {
            case 0x1602:
            case 0x1608:
                /* Three nodes in a row: type, Level and attribute, then ATK, then DEF. */
                level = (u8)((node->value & 0xf0) >> 4);
                nodeIndex = gOv002_Duel_EffectNodes[gOv002_Duel_EffectNodes[nodeIndex].next].next;
                break;
            case EMBODIMENT_OF_APOPHIS:
                switch (id) {
                case EMBODIMENT_OF_APOPHIS:
                case 0x172f:
                case STRONGHOLD_THE_MOVING_FORTRESS:
                case 0x1aca:
                    level = 4;
                    break;
                case METAL_REFLECT_SLIME:
                    level = 10;
                    break;
                }
                break;
            }
            break;
        case FIRST_ATTACHMENT_KIND:
            if (baseOnly == 0) {
                char *cursor = (char *)&DUEL + PLAYER_OFFSET(source) + SLOT_OFFSET(sourceSlot);

                sourceId = CURSOR_SLOT(cursor).card.id;
                if (sourceId != 0 && ((CURSOR_SLOT(cursor).flags >> 6) & 1) == 0) {
                    if (Card_GetType(sourceId) == CARD_TYPE_TRAP) {
                        if ((trapImmunity & ((player != source) + 1)) <= 0) {
                            /* The Trap works on this monster. */
                        } else {
                            break;
                        }
                    } else {
                        if ((spellImmunity & ((player != source) + 1)) > 0) {
                            break;
                        }
                    }
                    if (sourceId == 0x15e3 && level != 0) {
                        level -= 2;
                        if (level < 1) {
                            level = 1;
                        }
                    }
                }
            }
            break;
        }
    }
    if (baseOnly == 0) {
        for (side = 0; side < 2; side++) {
            int fieldId = SLOT(side, FIELD_SLOT).card.id;

            if (fieldId != 0) {
                u32 flags = SLOT(side, FIELD_SLOT).flags;
                u16 faceUp = SLOT(side, FIELD_SLOT).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags) != 0 &&
                        (spellImmunity & ((player != side) + 1)) <= 0 &&
                        fieldId == A_LEGENDARY_OCEAN &&
                        Ov002_SlotHasAttribute(player, slot, ATTR_WATER) != 0) {
                    level--;
                    if (level < 1) {
                        level = 1;
                    }
                }
            }
        }
    }
    return level;
}
