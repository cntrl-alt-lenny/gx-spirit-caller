#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

/* Keep the full-width source bitfield for the original load. */
typedef struct {
    u16 source : 16;
    u16 kind : 4;
    u16 : 12;
} DepartureLink;
typedef struct {
    DepartureLink link;
    u16 value;
    u16 next;
} DepartureNode;                    /* Ov002Node */

extern int Card_IsToon(int id);
extern int Card_IsSpirit(int id);
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *slot);
extern int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot,
        int check);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_ClassifyDependentDeparture(DepartureLink *node, int enabled, int modeBit24);
extern int Ov002_HasActiveBackRowCard(int player, int cardId);
extern int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause);

#define FACE_UP(p, s) ACTIVE(PLAYER_OFFSET(p), s)
#define SLOT_FLAGS(p, s) FLAGS(PLAYER_OFFSET(p), s)
#define ENABLED(p, s) EFFECT_ACTIVE(FACE_UP(p, s), SLOT_FLAGS(p, s))
#define AT(p, s) ((Ov002Slot *)((char *)&DUEL + PLAYER_OFFSET(p) + 0x30 + SLOT_OFFSET(s)))

/* The card in this slot leaves the field: sends away the cards that cannot stay without it. The
 * flags are those of Ov002_QueueSlotDeparture; 2 (destroyed) and 0x1000000 (to the grave) change
 * which linked cards go. */
void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags) {
    int i, i2, i3, i4;
    int id = Ov002_GetBattleCardIdBeforeAliases(self);
    int check = (flags & 8) == 0;
    int destroyed = (flags & 2) != 0;
    int flag4 = (flags & 4) != 0;
    int toGrave = (flags & 0x1000000) != 0;
    DepartureNode *node;
    int inherited;
    u16 next;

    switch (id) {
    case TOON_WORLD:
        if (check && destroyed) {
            for (i = 0; i < 2; i++) {
                int side = TURN.turnPlayer ^ i;
                int j;
                char *cursor = (char *)&DUEL + PLAYER_OFFSET(side);

                for (j = 0; j < MONSTER_SLOTS; cursor += sizeof(Ov002Slot), j++) {
                    u32 slotFlags = CURSOR_SLOT(cursor).flags;
                    u16 faceUp = CURSOR_SLOT(cursor).faceUp;

                    if (EFFECT_ACTIVE(faceUp, slotFlags)) {
                        if (Card_IsToon(Ov002_GetSlotCardId(side, j)) != 0) {
                            Ov002_QueueSlotDeparture(side, j, GRAVE, (side != player ? 1 : 0) + 2,
                                    id);
                        }
                    }
                }
            }
        }
        break;
    case CALL_OF_THE_HAUNTED:
    case BATTLE_SCARRED:
    case NINJITSU_ART_OF_TRANSFORMATION:
    case SOUL_RESURRECTION:
    case MIRACULOUS_DESCENT:
    case HYSTERIC_PARTY:
    case FUTURE_FUSION:
    case FOSSIL_EXCAVATION:
    case 0x1b65:
        /* The monsters linked to this card. */
        if (AT(player, slot)->card.id != 0 && ENABLED(player, slot)) {
            Ov002Slot *entry;
            int side, j;

            for (side = 0; side < 2; side++) {
                for (j = 0, entry = AT(side, 0); j <= FIELD_SLOT; entry++, j++) {
                    if (Ov002_GetSlotLinkKind(side, j, player, slot) != 0 && entry->card.id != 0 &&
                            Ov002_CanOpposingCardDestroySlot(side, j, id, slot, 1) != 0) {
                        Ov002_QueueSlotDeparture(side, j, GRAVE, (side != player ? 1 : 0) + 2, id);
                    }
                }
            }
        }
        break;
    case 0x17bf:
        if (AT(player, slot)->card.id != 0 && ENABLED(player, slot)) {
            char *cursor = (char *)&DUEL + PLAYER_OFFSET(player);
            int j;

            for (j = 0; j < MONSTER_SLOTS; j++, cursor += sizeof(Ov002Slot)) {
                int cardId = Ov002_GetSlotCardId(player, j);

                if ((cardId == 0x17c7 || (u32)cardId == 0x17c8) &&
                        CURSOR_SLOT(cursor).faceUp != 0) {
                    Ov002_QueueSlotDeparture(player, j, REMOVED, 2, id);
                }
            }
        }
        break;
    case PREMATURE_BURIAL:
    case FULFILLMENT_OF_THE_CONTRACT:
    case RE_FUSION:
    case SYMBOL_OF_HERITAGE:
        if (!destroyed) {
            break;
        }
    case 0x12d3:
    case AUTONOMOUS_ACTION_UNIT:
    case 0x1625:
        /* The equipped monster. */
        if (AT(player, slot)->card.id != 0 && ENABLED(player, slot)) {
            int equipped = Ov002_GetEquippedSlot(player, slot);

            if (equipped != NO_LINK) {
                int side = (u8)equipped, j = (u8)(equipped >> 8);

                if (AT(side, j)->card.id != 0 && FACE_UP(side, j) != 0) {
                    if (id == 0x1625 || id == FULFILLMENT_OF_THE_CONTRACT || (u32)id == RE_FUSION) {
                        Ov002_QueueSlotDeparture(side, j, REMOVED, side != player ? 1 : 0, id);
                    } else if (Ov002_CanOpposingCardDestroySlot(side, j, id, slot, 1) != 0) {
                        Ov002_QueueSlotDeparture(side, j, GRAVE, (side != player ? 1 : 0) + 2, id);
                    }
                }
            }
        }
        break;
    case DESTINY_BOARD:
    case SPIRIT_MESSAGE_I:
    case SPIRIT_MESSAGE_N:
    case SPIRIT_MESSAGE_A:
    case SPIRIT_MESSAGE_L:
        /* When one letter goes, all go. */
        if (slot >= FIRST_BACK_ROW && FACE_UP(player, slot) != 0 &&
                Ov002_HasActiveBackRowCard(player, DESTINY_BOARD) != 0) {
            char *row = (char *)&DUEL + PLAYER_OFFSET(player);
            Ov002Slot *entry = (Ov002Slot *)(row + 0x30 + FIRST_BACK_ROW * 0x14);
            char *cursor = row + FIRST_BACK_ROW * 0x14;
            int j;

            for (j = FIRST_BACK_ROW; j < FIELD_SLOT; entry++, cursor += sizeof(Ov002Slot), j++) {
                if (j != slot && entry->card.id != 0 && CURSOR_SLOT(cursor).faceUp != 0) {
                    switch (entry->card.id) {
                    case DESTINY_BOARD:
                    case SPIRIT_MESSAGE_I:
                    case SPIRIT_MESSAGE_N:
                    case SPIRIT_MESSAGE_A:
                    case SPIRIT_MESSAGE_L:
                        Ov002_QueueSlotDeparture(player, j, GRAVE, 0, DESTINY_BOARD);
                        break;
                    }
                }
            }
        }
        break;
    case 0x17ad:
    case 0x17ae:
    case THE_FIRST_SARCOPHAGUS:
        if (slot >= FIRST_BACK_ROW && FACE_UP(player, slot) != 0 &&
                Ov002_HasActiveBackRowCard(player, THE_FIRST_SARCOPHAGUS) != 0) {
            char *row = (char *)&DUEL + PLAYER_OFFSET(player);
            Ov002Slot *entry = (Ov002Slot *)(row + 0x30 + FIRST_BACK_ROW * 0x14);
            char *cursor = row + FIRST_BACK_ROW * 0x14;
            int j;

            for (j = FIRST_BACK_ROW; j < FIELD_SLOT; entry++, cursor += sizeof(Ov002Slot), j++) {
                if (j != slot && entry->card.id != 0 && CURSOR_SLOT(cursor).faceUp != 0) {
                    if (entry->card.id == 0x17ad || (int)entry->card.id == 0x17ae ||
                            entry->card.id == THE_FIRST_SARCOPHAGUS) {
                        Ov002_QueueSlotDeparture(player, j, GRAVE, 0, THE_FIRST_SARCOPHAGUS);
                    }
                }
            }
        }
        break;
    case SPIRITUAL_ENERGY_SETTLE_MACHINE:
        if (slot >= FIRST_BACK_ROW && ENABLED(player, slot)) {
            char *cursor;
            Ov002Slot *entry;
            int side, j;

            for (i4 = 0; i4 < 2; i4++) {
                side = TURN.turnPlayer ^ i4;
                cursor = (char *)&DUEL + PLAYER_OFFSET(side);
                entry = &CURSOR_SLOT(cursor);
                for (j = 0; j < MONSTER_SLOTS; cursor += sizeof(Ov002Slot), entry++, j++) {
                    if (CURSOR_SLOT(cursor).faceUp != 0 && Card_IsSpirit(entry->card.id) != 0) {
                        Ov002_QueueSlotDeparture(side, j, HAND, side != player ? 1 : 0,
                                SPIRITUAL_ENERGY_SETTLE_MACHINE);
                    }
                }
            }
        }
        break;
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
        /* The monsters marked with this card's own effect. */
        if (self->faceUp != 0) {
            int side, j, k;

            for (k = 0; k < 2; k++) {
                side = TURN.turnPlayer ^ k;
                for (j = 0; j < MONSTER_SLOTS; j++) {
                    if (Ov002_SlotHasEffect(side, j, id) != 0) {
                        Ov002_QueueSlotDeparture(side, j, GRAVE, (side != player ? 1 : 0) + 2, id);
                    }
                }
            }
        }
        break;
    case COMMON_SOUL:
        if (slot >= FIRST_BACK_ROW && ENABLED(player, slot)) {
            Ov002Slot *slots = AT(player, 0);
            int side, j;

            for (i3 = 0; i3 < 2; i3++) {
                side = TURN.turnPlayer ^ i3;
                for (j = 0; j < MONSTER_SLOTS; j++) {
                    if (Ov002_SlotHasEffectValue(side, j, id, COPY(slots[slot].card)) != 0) {
                        Ov002_QueueSlotDeparture(side, j, HAND, side != player ? 1 : 0, id);
                    }
                }
            }
        }
        break;
    case 0x1a95: {
        Ov002Slot *entry;
        int side, j;

        for (i2 = 0; i2 < 2; i2++) {
            side = TURN.turnPlayer ^ i2;
            entry = AT(side, 0);
            for (j = 0; j <= FIELD_SLOT; entry++, j++) {
                if ((Ov002_GetSlotLinkKind(side, j, player, slot) != 0 ||
                        Ov002_SlotHasEffectValue(side, j, id, COPY(self->card)) != 0) &&
                        entry->card.id != 0 &&
                        Ov002_CanOpposingCardDestroySlot(side, j, id, slot, 0) != 0) {
                    Ov002_QueueSlotDeparture(side, j, GRAVE, (side != player ? 1 : 0) + 2, id);
                }
            }
        }
        break;
    }
    }

    /* Then the cards that are linked to it. */
    next = self->chain;
    if (next == 0) {
        return;
    }
    inherited = flags & 0x400000;
    do {
        node = (DepartureNode *)&gOv002_Duel_EffectNodes[next];
        int departure = Ov002_ClassifyDependentDeparture(&node->link, destroyed, toGrave);

        next = node->next;
        if (departure != 0) {
            int source = node->link.source;
            int side = (u8)source, j = (u8)(source >> 8);
            int destroy = departure == 1 ? 2 : 0;

            Ov002_QueueSlotDeparture(side, j, GRAVE,
                    destroy + (destroyed << 20) + (flag4 << 21) + inherited, 0);
        }
    } while (next != 0);
}
