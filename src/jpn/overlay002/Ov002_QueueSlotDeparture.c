#include "../game/ov002_duel_labels.h"
#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

enum { ICON_RITUAL = 6 };

/* A slot row changes the byte offset calculation used by the following two loads. */
extern unsigned char gOv002_Duel_BattlePosition[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsToken(int id);

/* kind is the area the card goes to, or a slot number. Flag bits: 1 the cause is an opposing card,
 * 2 destroyed, 8 skips the Dark Magician of Chaos and Degenerate Circuit redirects (and Toon
 * World's dependents), 0x30 fusion material, 0x1000 tribute, 0x10000 no immunity checks, 0x40000
 * to the other side. Returns 1 if the card leaves. */
int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause) {
    int id, copy, mask;
    int player = side & 1;
    int row = player * (int)sizeof(Ov002Player);
    int offset = SLOT_OFFSET(slot);
    char *slots = (char *)&DUEL + row + 0x30;
    int opposing, check, destroyed, toGrave;

    id = ((Ov002Slot *)(slots + offset))->card.id;
    if (!(flags & 0x10000)) {
        if (Card_GetType(cause) == CARD_TYPE_SPELL) {
            if (Ov002_IsUnaffectedBySpell(side, slot, (flags & 1) > 0)) {
                return 0;
            }
        } else if (Card_GetType(cause) == CARD_TYPE_TRAP) {
            if (Ov002_IsUnaffectedByTrap(side, slot, (flags & 1) > 0)) {
                return 0;
            }
        }
    }
    if (slot <= LAST_MONSTER_SLOT && (flags & 2)) {
        /* The attached card is destroyed instead. */
        if (Ov002_CountEnabledSlotLinksById(side, slot, HEAVY_MECH_SUPPORT_PLATFORM)) {
            int attached = Ov002_FindAttachedUnion(side, slot, 1);

            Ov002_QueueSlotDeparture((u8)attached, (u8)((u16)attached >> 8), GRAVE, 2, 0);
            return 0;
        }
    }
    if (slot >= FIRST_BACK_ROW && (flags & 2) && cause) {
        if (Ov002_SlotHasEffect(side, slot, MAGIC_REFLECTOR)) {
            return 0;
        }
    }
    if (kind != GRAVE && kind != REMOVED) {
        if ((FLAGS(row, slot) >> 3) & 1) {
            if (cause != FIBER_JAR && cause != GOBLIN_OUT_OF_THE_FRYING_PAN) {
                return 0;
            }
        }
    }
    if (id != 0) {
        mask = 1 << (slot + (side << 4));
        if (!(DUEL.leavingSlots & mask)) {
            u32 cardRow = (u32)player * sizeof(Ov002Player);
            u32 cardOffset = (u32)slot * sizeof(Ov002Slot);

            opposing = (flags & 1) != 0;
            copy = ((Ov002CardWord *)((char *)&DUEL + cardRow + 0x30 + cardOffset))->player +
                    (((Ov002CardWord *)((char *)&DUEL + cardRow + 0x30 + cardOffset))->index << 1);
            check = !(flags & 8);
            toGrave = kind == GRAVE && !Card_IsToken(id);
            destroyed = (flags & 2) != 0;
            SlotDepartureEvent event = {0};

            if (kind == GRAVE) {
                if (DUEL.removeInstead & 1) {
                    kind = REMOVED;
                }
                if ((DUEL.removeInstead & 2) && Card_IsMonster(id)) {
                    kind = REMOVED;
                }
                if ((DUEL.removeInstead & 4) && !(copy & 1)) {
                    kind = REMOVED;
                }
                if ((DUEL.removeInstead & 8) && (copy & 1) == 1) {
                    kind = REMOVED;
                }
                if (kind == REMOVED) {
                    toGrave = 0;
                }
            }
            if (check && kind > FIELD_SLOT &&
                    Ov002_IsCardActiveAt(side, slot, DARK_MAGICIAN_OF_CHAOS)) {
                kind = REMOVED;
                toGrave = 0;
            }
            if (Card_GetIcon(cause) == ICON_RITUAL && Ov002_CountActiveCards(SAMSARA)) {
                kind = DECK;
                toGrave = 0;
            }
            if (check && kind == HAND && Card_IsMonster(id) &&
                    Ov002_CountActiveCards(DEGENERATE_CIRCUIT)) {
                kind = REMOVED;
            }
            event.copy = copy;
            event.controller = side;
            event.slot = slot;
            /* The battlePosition and faceUp loads use the same byte offsets as the copy above. */
            event.battlePosition = *(u16 *)(gOv002_Duel_BattlePosition + cardRow + cardOffset);
            event.faceUp = *(u16 *)(gOv002_Duel_SlotActive + cardRow + cardOffset);
            event.sourcePlayer = side ^ opposing;
            event.countsAsDestroyed = destroyed;
            event.skipCheck = check == 0;
            event.destination = kind;
            DUEL.leavingSlots |= mask;
            if (flags & 0x30) {
                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_RECORD_FUSION_MATERIAL, slot, gOv002_FusionMaterials[slot],
                        event.copy);
            }
            if (flags & 0x1000) {
                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_TRIBUTE_CARD, slot,
                        kind, event.copy);
            } else if (destroyed) {
                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD, slot,
                        (u8)kind | ((u8)((u8)(opposing & 15) |
                                ((u8)(event.skipCheck & 15) << 4)) << 8),
                        event.copy);
            } else if (kind <= FIELD_SLOT) {
                int otherSide = (flags & 0x40000) > 0;

                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_MOVE_SLOT,
                        (u8)side | ((u8)slot << 8), (u8)(side ^ otherSide) | ((u8)kind << 8), 0);
            } else if (Card_IsToken(id)) {
                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD, slot,
                        0x10, event.copy);
            } else if (kind == REMOVED) {
                if (flags & 0x20) {
                    flags = (flags & ~0x20) | 0x10;
                }
                Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY,
                        slot & 255, flags, event.copy);
            } else {
                int owner = ((flags & 0x40000) > 0) ^
                        ((Ov002Slot *)(slots + offset))->card.player;
                int index = 0;

                /* 1 puts the card after the last one of the pile, 0 before the first. */
                switch (kind) {
                case HAND:
                    index = (int)gOv002_Duel.players[owner & 1].handCount;
                    break;
                case EXTRA_DECK:
                    index = 1;
                    break;
                case DECK:
                    if (flags & 0x800000) {
                        index = 1;
                    }
                    break;
                case GRAVE:
                    index = 1;
                    break;
                }
                Ov002_QueueCommand(DUEL_CMD_MOVE_CARD_FROM_SLOT, player | ((slot & 31) << 1),
                        (owner & 1) | ((kind & 31) << 1) | ((index & 1023) << 6), flags);
            }
            if (kind > FIELD_SLOT) {
                Ov002_HandleSlotDepartureEffects(event, (Ov002Slot *)(slots + offset), cause,
                        flags | (cause ? 0x80000 : 0));
                if (!Card_IsToken(id)) {
                    Ov002_RecordEvent(27, event.raw);
                }
            }
            Ov002_QueueDependentDepartures((Ov002Slot *)(slots + offset), side, slot,
                    flags | (toGrave ? 0x1400000 : 0));
            return 1;
        }
    }
    return 0;
}
