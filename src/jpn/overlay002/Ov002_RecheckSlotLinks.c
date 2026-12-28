#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_core.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_field.h"

extern unsigned int Card_GetType(int id);
extern u16 Ov002_FindLinkSourceById(int side, int slot, int sourceId, int requireActive);
extern u16 Ov002_FindActiveLinkSourceByFlag5(int side, int slot, int sourceId, int flag5);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);
extern void Ov002_ProcessFaceDownSlotLinks(int player, int slot);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

#define SLOT_COPY(p, s) \
    (DUEL.players[(p) & 1].slots[s].card.player + (DUEL.players[(p) & 1].slots[s].card.index << 1))

/* Looks again at the links on a face-up slot and queues at most one consequence: destroying a
 * linked card that may no longer be there or no longer fits, negating one without destroying it
 * (Rare Metalmorph), or removing a link. Returns 1 if it queued one. A face-down slot goes to
 * Ov002_ProcessFaceDownSlotLinks instead. */
int Ov002_RecheckSlotLinks(int player, int slot) {
    Ov002Node *node;
    int sourceSlot, sourceId, sourcePlayer;
    int rod, count, metalmorph;
    Ov002CardStats stats;

    int source;
    char *self;
    int next;
    char *faces = gOv002_Duel_SlotActive + PLAYER_OFFSET(player);
    int slotOffset = SLOT_OFFSET(slot);

    if (*(u16 *)(faces + slotOffset) == 0) {
        Ov002_ProcessFaceDownSlotLinks(player, slot);
    } else {
        rod = Ov002_FindLinkSourceById(player, slot, ROD_OF_SILENCE_KAY_EST, 1);
        count = Ov002_CountActiveCardsOf(player, 0x14ca, -1);
        metalmorph = Ov002_FindActiveLinkSourceByFlag5(player, slot, RARE_METALMORPH, 0);
        Ov002_ComputeCardStats(player, slot, &stats);
        next = *(u16 *)(gOv002_SlotEffectChains + PLAYER_OFFSET(player) + slotOffset);
        if (next != 0) {
            self = (char *)&DUEL + PLAYER_OFFSET(player) + slotOffset;
            do {
                source = *(u16 *)((char *)gOv002_Duel_EffectNodes + next * 8);
                node = (Ov002Node *)((char *)gOv002_Duel_EffectNodes + next * 8);
                next = node->next;
                sourcePlayer = source & 0xff;
                sourceSlot = (source >> 8) & 0xff;
                if (node->kind >= 6) {
                    sourceId = DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id;
                    if ((node->kind >= 10 || node->unk2 != 0) && sourceSlot >= FIRST_BACK_ROW &&
                            Card_GetType(sourceId) != CARD_TYPE_TRAP) {
                        if (rod != 0xffff && rod != source) {
                            Ov002_DisableSlotCopyAndShowNegation(sourcePlayer, sourceSlot,
                                    SLOT_COPY(sourcePlayer, sourceSlot));
                            Ov002_QueueSetSlotFlag(sourcePlayer, sourceSlot, 7, 1);
                            Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot,
                                    (rod & 0xff) != sourcePlayer, ROD_OF_SILENCE_KAY_EST);
                            return 1;
                        }
                        if (count != 0 && stats.kind == 15) {
                            Ov002_DisableSlotCopyAndShowNegation(sourcePlayer, sourceSlot,
                                    SLOT_COPY(sourcePlayer, sourceSlot));
                            Ov002_QueueSetSlotFlag(sourcePlayer, sourceSlot, 7, 1);
                            Ov002_DestroySlotByCardId(
                                    sourcePlayer, sourceSlot, player != sourcePlayer, 0x14ca);
                            return 1;
                        }
                        if (metalmorph != 0xffff && stats.kind == 7) {
                            Ov002_DisableSlotCopyAndShowNegation(sourcePlayer, sourceSlot,
                                    SLOT_COPY(sourcePlayer, sourceSlot));
                            Ov002_QueueAddSlotEffect(
                                    sourcePlayer, sourceSlot, BLUE_EYES_SHINING_DRAGON, 5, 0);
                            Ov002_QueueSetSlotFlag(
                                    metalmorph & 0xff, ((u16)metalmorph >> 8) & 0xff, 5, 1);
                            return 1;
                        }
                    }
                    {
                        u32 flags = *(u32 *)(self + 0x40);
                        if (EFFECT_ACTIVE(*(u16 *)(self + 0x38), flags)) {
                            switch (Ov002_GetSlotCardId(player, slot)) {
                            case 0x14c4:
                            case 0x14c7:
                                if ((node->kind >= 10 || node->unk2 != 0) &&
                                        sourceSlot >= FIRST_BACK_ROW &&
                                        Card_GetType(sourceId) != CARD_TYPE_TRAP) {
                                    int opposing;
                                    Ov002_DisableSlotCopyAndShowNegation(sourcePlayer,
                                            sourceSlot, SLOT_COPY(sourcePlayer, sourceSlot));
                                    Ov002_QueueSetSlotFlag(sourcePlayer, sourceSlot, 7, 1);
                                    opposing = player != sourcePlayer;
                                    Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, opposing,
                                            Ov002_GetSlotCardId(player, slot));
                                    return 1;
                                }
                                break;
                            case TYRANT_DRAGON:
                            case FIEND_SKULL_DRAGON:
                            case ANCIENT_GEAR_ENGINEER:
                                if ((node->kind >= 10 || node->unk2 != 0) &&
                                        sourceSlot >= FIRST_BACK_ROW &&
                                        Card_GetType(sourceId) == CARD_TYPE_TRAP) {
                                    Ov002_DisableSlotCopyAndShowNegation(sourcePlayer,
                                            sourceSlot, SLOT_COPY(sourcePlayer, sourceSlot));
                                    Ov002_QueueSetSlotFlag(sourcePlayer, sourceSlot, 7, 1);
                                    Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot,
                                            player != sourcePlayer, FIEND_SKULL_DRAGON);
                                    return 1;
                                }
                                break;
                            }
                        }
                    }
                    switch (node->kind) {
                    case 10:
                    case 11: {
                        Ov002Effect equip = {0};
                        equip.player = (u16)sourcePlayer;
                        equip.slot = (u16)sourceSlot;
                        equip.category = 1;
                        equip.copy = (u16)SLOT_COPY(sourcePlayer, sourceSlot);
                        equip.id = sourceId;
                        if (Ov002_MeetsEquipRules(&equip, player, slot) == 0) {
                            Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 0, 0);
                            return 1;
                        }
                        break;
                    }
                    case 6:
                        switch (DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id) {
                        case GRADIUS_OPTION:
                        case 0x19ed:
                            if (Ov002_GetSlotCardId(player, slot) == 0x1a74) {
                                Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 0, 0);
                                return 1;
                            }
                        }
                        break;
                    case 13:
                        if (Ov002_GetSlotCardId(player, slot) == 0x1a74) {
                            Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 0, 0);
                            return 1;
                        }
                        break;
                    case 7:
                        if (sourceId == RARE_METALMORPH && stats.kind != 7) {
                            Ov002_QueueRemoveSlotEffectByPair(player, slot, source, 1);
                            return 1;
                        }
                        break;
                    }
                }
            } while (next != 0);
        }
    }
    return 0;
}
