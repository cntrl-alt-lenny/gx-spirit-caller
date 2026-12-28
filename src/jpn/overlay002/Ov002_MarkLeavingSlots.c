#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_field.h"

/* An effect node with the source as a bit field, which the code here needs to match. */
typedef struct { u16 source:16; u16 kind:4; u16 rest:12; u16 value; u16 next; } DepartureLink;
extern DepartureLink gOv002_Duel_EffectNodes[];

extern unsigned int Card_GetType(int id);
extern int Card_IsToon(int id);
extern int Card_IsSpirit(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CanOpposingCardDestroySlot(int player, int slot, int cardId, int sourceSlot,
        int check);
extern u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_ClassifyDependentDeparture(DepartureLink *node, int enabled, int modeBit24);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposing);
extern int Ov002_IsUnaffectedByTrap(int player, int slot, int opposing);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);
extern int Ov002_HasActiveBackRowCard(int player, int cardId);

#define FACE_UP(p, s) ACTIVE(PLAYER_OFFSET(p), s)
#define CARD(p, s) (&SLOT(p, s).card)
#define IS_ACTIVE(p, s) EFFECT_ACTIVE(FACE_UP(p, s), FLAGS(PLAYER_OFFSET(p), s))

/* Marks in DUEL.leavingSlots that this slot's card is leaving, then every card that has to leave
 * with it. flags: bit 1 the card is being destroyed (a Union or a counter can take its place),
 * bit 3 keeps the Toons when 0x12be is destroyed. sourceId and opposing describe the card doing
 * it. */
void Ov002_MarkLeavingSlots(int player, int slot, int flags, int sourceId, int opposing)
{
    int destroying = (flags & 2) > 0;
    int cardId = Ov002_GetSlotCardId(player, slot);
    int i, j;
    DepartureLink *link;
    int next;
    if (Card_GetType(sourceId) == CARD_TYPE_SPELL) {
        if (Ov002_IsUnaffectedBySpell(player, slot, opposing) != 0) return;
    } else if (Card_GetType(sourceId) == CARD_TYPE_TRAP) {
        if (Ov002_IsUnaffectedByTrap(player, slot, opposing) != 0) return;
    }
    if (slot <= LAST_MONSTER_SLOT && destroying &&
            Ov002_CountEnabledSlotLinksById(player, slot, 0x1825) != 0) {
        /* The attached Union leaves instead. */
        int pair = Ov002_FindAttachedUnion(player, slot, 1);
        Ov002_MarkLeavingSlots((u8)pair, (u8)((u16)pair >> 8), 2, 0, 0);
        return;
    }
    if (slot >= FIRST_BACK_ROW && destroying && sourceId != 0 &&
            Ov002_SlotHasEffect(player, slot, 0x1513) != 0) {
        /* A counter is used up instead. */
        Ov002_QueueChangeCountersByEffect(player, slot, -1, 0x1513);
        return;
    }
    if (cardId == 0) return;
    if (DUEL.leavingSlots & (1 << (slot + (player << 4)))) return;
    DUEL.leavingSlots |= 1 << (slot + (player << 4));
    switch (cardId) {
    case 0x12be:
        if (!(flags & 8) && destroying) {
            for (i = 0; i < 2; i++) {
                /* row steps by one slot: +0x38 face up, +0x40 flags */
                char *row = (char *)&DUEL + PLAYER_OFFSET(i);
                for (j = 0; j < MONSTER_SLOTS; j++, row += sizeof(Ov002Slot)) {
                    u32 slotFlags = *(u32 *)(row + 0x40);
                    u16 face = *(u16 *)(row + 0x38);
                    if (EFFECT_ACTIVE(face, slotFlags)) {
                        if (Card_IsToon(Ov002_GetSlotCardId(i, j)) != 0)
                            Ov002_MarkLeavingSlots(i, j, 2, 0, i != player ? 1 : 0);
                    }
                }
            }
        }
        break;
    case CALL_OF_THE_HAUNTED:
    case BATTLE_SCARRED:
    case 0x1768:
    case SOUL_RESURRECTION:
    case MIRACULOUS_DESCENT:
    case 0x1a42:
    case FUTURE_FUSION:
    case FOSSIL_EXCAVATION:
    case 0x1b65:
        /* Destroys the cards linked to it. */
        if (IS_ACTIVE(player, slot)) {
            for (i = 0; i < 2; i++) {
                Ov002CardWord *card = CARD(i, 0);
                for (j = 0; j <= FIELD_SLOT;
                        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)), j++) {
                    if (Ov002_GetSlotLinkKind(i, j, player, slot) != 0 && card->id != 0 &&
                            Ov002_CanOpposingCardDestroySlot(i, j, cardId, slot, 1) != 0)
                        Ov002_MarkLeavingSlots(i, j, 2, cardId, i != player ? 1 : 0);
                }
            }
        }
        break;
    case 0x1366:
    case 0x1880:
    case 0x1881:
    case 0x19d7:
        if (!destroying) break;
    case 0x12d3:
    case 0x15e6:
    case 0x1625:
        /* The monster it is equipped to leaves too. */
        if (IS_ACTIVE(player, slot)) {
            int pair = Ov002_GetEquippedSlot(player, slot);
            if (pair != 0xffff) {
                int x = (u8)pair, y = (u8)(pair >> 8);
                /* CARD(x, y)->id, spelt out because the macro does not match here. */
                if (((Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(x) + 0x30 +
                                SLOT_OFFSET(y)))->id != 0 &&
                        FACE_UP(x, y) != 0) {
                    if (cardId == 0x1625 || cardId == 0x1880 || (u32)cardId == 0x1881)
                        Ov002_MarkLeavingSlots(x, y, 0, cardId, x != player ? 1 : 0);
                    else if (Ov002_CanOpposingCardDestroySlot(x, y, cardId, slot, 1) != 0)
                        Ov002_MarkLeavingSlots(x, y, 2, cardId, x != player ? 1 : 0);
                }
            }
        }
        break;
    case DESTINY_BOARD:
    case SPIRIT_MESSAGE_I:
    case SPIRIT_MESSAGE_N:
    case SPIRIT_MESSAGE_A:
    case SPIRIT_MESSAGE_L:
        if (slot >= FIRST_BACK_ROW && FACE_UP(player, slot) != 0 &&
                Ov002_HasActiveBackRowCard(player, DESTINY_BOARD) != 0) {
            char *base = (char *)&DUEL + PLAYER_OFFSET(player);
            Ov002CardWord *card = (Ov002CardWord *)(base + 0x94);     /* first back row slot */
            char *row = base + 0x64;                                  /* steps with it */
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++,
                    card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)),
                    row += sizeof(Ov002Slot)) {
                if (i != slot && card->id != 0 && *(u16 *)(row + 0x38) != 0) {
                    switch (card->id) {
                    case DESTINY_BOARD:
                    case SPIRIT_MESSAGE_I:
                    case SPIRIT_MESSAGE_N:
                    case SPIRIT_MESSAGE_A:
                    case SPIRIT_MESSAGE_L:
                        Ov002_MarkLeavingSlots(player, i, 0, DESTINY_BOARD, 0);
                        break;
                    }
                }
            }
        }
        break;
    case 0x17ad:
    case 0x17ae:
    case 0x17af:
        if (slot >= FIRST_BACK_ROW && FACE_UP(player, slot) != 0 &&
                Ov002_HasActiveBackRowCard(player, 0x17af) != 0) {
            char *base = (char *)&DUEL + PLAYER_OFFSET(player);
            Ov002CardWord *card = (Ov002CardWord *)(base + 0x94);     /* first back row slot */
            char *row = base + 0x64;                                  /* steps with it */
            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++,
                    card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)),
                    row += sizeof(Ov002Slot)) {
                if (i != slot && card->id != 0 && *(u16 *)(row + 0x38) != 0) {
                    if (card->id == 0x17ad || (int)card->id == 0x17ae || card->id == 0x17af)
                        Ov002_MarkLeavingSlots(player, i, 0, 0x17af, 0);
                }
            }
        }
        break;
    case SPIRITUAL_ENERGY_SETTLE_MACHINE:
        /* The face-up Spirits leave with it. */
        if (slot >= FIRST_BACK_ROW && IS_ACTIVE(player, slot)) {
            for (i = 0; i < 2; i++) {
                char *row = (char *)&DUEL + PLAYER_OFFSET(i);
                Ov002CardWord *card = (Ov002CardWord *)(row + 0x30);
                for (j = 0; j < MONSTER_SLOTS; row += sizeof(Ov002Slot),
                        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)), j++) {
                    if (*(u16 *)(row + 0x38) != 0 && Card_IsSpirit(card->id) != 0)
                        Ov002_MarkLeavingSlots(i, j, 0, SPIRITUAL_ENERGY_SETTLE_MACHINE,
                                i != player ? 1 : 0);
                }
            }
        }
        break;
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
        /* Destroys the monsters that carry its effect. */
        if (FACE_UP(player, slot) != 0) {
            for (i = 0; i < 2; i++) {
                Ov002CardWord *card = CARD(i, 0);
                for (j = 0; j < MONSTER_SLOTS;
                        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)), j++) {
                    if (card->id != 0 && Ov002_SlotHasEffect(i, j, cardId) != 0 &&
                            Ov002_CanOpposingCardDestroySlot(i, j, cardId, slot, 0) != 0)
                        Ov002_MarkLeavingSlots(i, j, 2, cardId, i != player ? 1 : 0);
                }
            }
        }
        break;
    case COMMON_SOUL:
        if (slot >= FIRST_BACK_ROW && IS_ACTIVE(player, slot)) {
            Ov002Slot *slots = (Ov002Slot *)CARD(player, 0);
            for (i = 0; i < 2; i++) {
                for (j = 0; j < MONSTER_SLOTS; j++) {
                    if (Ov002_SlotHasEffectValue(i, j, cardId,
                                slots[slot].card.index * 2 + slots[slot].card.player) != 0)
                        Ov002_MarkLeavingSlots(i, j, 0, cardId, i != player ? 1 : 0);
                }
            }
        }
        break;
    case 0x1a95:
        for (i = 0; i < 2; i++) {
            Ov002CardWord *card = CARD(i, 0);
            for (j = 0; j <= FIELD_SLOT;
                    card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)), j++) {
                if (Ov002_GetSlotLinkKind(i, j, player, slot) != 0 && card->id != 0 &&
                        Ov002_CanOpposingCardDestroySlot(i, j, cardId, slot, 0) != 0)
                    Ov002_MarkLeavingSlots(i, j, 2, cardId, i != player ? 1 : 0);
            }
        }
        break;
    }
    /* Then the cards that the links on this slot drag along. */
    next = CHAIN(PLAYER_OFFSET(player), slot);
    if (next == 0) return;
    do {
        link = &gOv002_Duel_EffectNodes[next];
        int result = Ov002_ClassifyDependentDeparture(link, destroying, 0);
        next = link->next;
        if (result != 0) {
            int pair = link->source;
            int x = (u8)pair, y = (u8)(pair >> 8);
            int linkFlags = result == 1 ? 2 : 0;
            Ov002_MarkLeavingSlots(x, y, linkFlags, 0, x != player ? 1 : 0);
        }
    } while (next != 0);
}
