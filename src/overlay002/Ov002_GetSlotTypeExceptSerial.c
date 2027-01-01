#include "game/ov002_effects.h"
#include "game/ov002_chain.h"
#include "game/card_ids.h"
#include "game/ov002_duel.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_field.h"

extern unsigned int Card_GetType(int id);

/* The monster type of the card in the slot, or 0 for an empty slot. For a face-up monster the
 * effects that change the type count too, and the one with the latest serial wins.
 * `exclude` is the serial of a card to leave out. */
int Ov002_GetSlotTypeExceptSerial(int player, int slot, int exclude) {
    int i, side;
    int latestSerial, result;
    latestSerial = 0;
    int id = SLOT(player, slot).card.id;
    int spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    int trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    int blocked;
    char *row;
    /* Spelled out, as plain indexing gives other addressing than the original. */
    const int slotsOffset = (int)&((Ov002Player *)0)->slots;

    if (id == 0) {
        return 0;
    }
    result = Card_GetType(id);
    if (slot >= MONSTER_SLOTS) {
        return (u16)result;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return (u16)result;
    }
    if (id == 0x19ed) {
        int pair = Ov002_GetEquippedSlot(player, slot);
        if (pair != NO_LINK) {
            return Ov002_GetSlotType((u8)pair, (u8)((u16)pair >> 8));
        }
    }
    for (side = 0; side < 2; side++) {
        row = (char *)&DUEL.players[side & 1];
        i = 0;
        blocked = trapImmunity & ((player != side) + 1);
        for (; i < MONSTER_SLOTS; i++) {
            Ov002Slot *slots = (Ov002Slot *)(row + slotsOffset);
            if (Ov002_IsCardActiveAt(side, i, PARASITE_PARACIDE) &&
                Ov002_SlotHasEffectValue(side, i, PARASITE_PARACIDE, player)) {
                if (slots[0].serial > latestSerial && exclude != slots[0].serial) {
                    latestSerial = slots[0].serial;
                    result = 10;
                }
            }
            if (blocked <= 0 && Ov002_IsCardActiveAt(side, i + FIRST_BACK_ROW, DNA_SURGERY)) {
                if (slots[FIRST_BACK_ROW].serial > latestSerial &&
                    exclude != slots[FIRST_BACK_ROW].serial &&
                    slots[FIRST_BACK_ROW].counter != 0) {
                    latestSerial = slots[FIRST_BACK_ROW].serial;
                    result = slots[FIRST_BACK_ROW].counter;
                }
            }
            row += sizeof(Ov002Slot);
        }
    }
    /* From here on `side` is the index of a link; the build depends on this reuse. */
    side = SLOT(player, slot).chain;
    if (side) {
        do {
            Ov002Node *node = &gOv002_Duel_EffectNodes[side];
            int key = node->pair;
            int kind = node->kind;
            int owner = (u8)key;
            int sourceSlot = (u8)(key >> 8);

            side = node->next;
            switch (kind) {
            case 1:
            case 2:
            case 3:
            case 4:
                switch (key) {
                case D_TRIBE:
                    if (node->value > latestSerial) {
                        latestSerial = node->value;
                        result = 1;
                    }
                    break;
                }
                break;
            case 5:
                switch (key) {
                case 0x1602:
                case 0x1608:
                    if (latestSerial == 0) {
                        result = (u8)(node->value >> 8);
                        side = gOv002_Duel_EffectNodes[
                                gOv002_Duel_EffectNodes[side].next].next;
                    }
                    break;
                case EFFECT_KEY_TRAP_MONSTER_RESERVATION:
                    if (latestSerial == 0) {
                        switch (id) {
                        case EMBODIMENT_OF_APOPHIS:
                            result = 20;
                            break;
                        case METAL_REFLECT_SLIME:
                            result = 14;
                            break;
                        case 0x172f:
                            result = 2;
                            break;
                        case STRONGHOLD_THE_MOVING_FORTRESS:
                        case 0x1aca:
                            result = 7;
                            break;
                        }
                    }
                    break;
                }
                break;
            case EQUIPMENT_LINK: {
                int other = SLOT(owner, sourceSlot).card.id;
                if (other && EFFECT_ACTIVE(SLOT(owner, sourceSlot).faceUp,
                                           SLOT(owner, sourceSlot).flags) &&
                    SLOT(owner, sourceSlot).serial > latestSerial &&
                    exclude != SLOT(owner, sourceSlot).serial) {
                    switch (Card_GetType(other)) {
                    case CARD_TYPE_TRAP:
                        if ((trapImmunity & ((player != owner) + 1)) <= 0) {
                            break;
                        }
                        continue;
                    default:
                        if ((spellImmunity & ((player != owner) + 1)) > 0) {
                            continue;
                        }
                        break;
                    }
                    if (other == DRAGONIC_ATTACK) {
                        latestSerial = SLOT(owner, sourceSlot).serial;
                        result = 1;
                    }
                }
                break;
            }
            }
        } while (side);
    }
    return (u16)result;
}
