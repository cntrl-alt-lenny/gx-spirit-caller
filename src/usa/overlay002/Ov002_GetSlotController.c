#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"
#include "../game/card_data.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

enum {
    OWNERS_SEAL = 0x1857
};

extern u32 Card_GetType(int id);
extern int Card_GetFlipKind(int id);

/* Who should control the card in a slot: its owner, or the other player with slot flag 0 set,
 * unless an effect on the slot names a player; the last one counts.
 * With keptOnly, only effects of kind 5 count, not links to other cards nor effects of kind 1. */
int Ov002_GetSlotController(int player, int slot, int keptOnly) {
    int playerOffset = PLAYER_OFFSET(player);
    int slotOffset = SLOT_OFFSET(slot);
    int controller = ((Ov002CardWord *)((char *)&DUEL + playerOffset + 0x30 + slotOffset))->player;
    int baseController = controller;    /* the owner, until a link names another player */
    int immunity = Ov002_GetSpellImmunityMask(player, slot);
    int index;
    Ov002Node *node;
    int effectId;

    if (Ov002_CountActiveCardsExceptSides(0x1632, player, immunity)) {
        return controller;
    }
    /* Keep the byte offset for flags and chain to match the indexed load. */
    controller ^= FLAGS(playerOffset, slot) & 1;
    index = CHAIN(playerOffset, slot);
    while (index) {
        node = &gOv002_Duel_EffectNodes[index];
        effectId = node->effectId;
        index = node->next;
        switch (node->kind) {
        case 1:
            if (keptOnly) {
                break;
            }
        case 5:
            if (Card_GetFlipKind(effectId) == 1) {
                if (Ov002_CountActiveCards(ROYAL_COMMAND)) {
                    break;
                }
                if (Ov002_CountActiveCards(FIEND_SKULL_DRAGON)) {
                    break;
                }
            }
            switch (effectId) {
            case 0x11cf:
            case 0x1227:
            case BRAIN_CONTROL:
            case MIND_CONTROL:
            case MAGICAL_ARM_SHIELD:
            case CHANGE_OF_HEART:
            case SNATCH_STEAL:
            case JOWLS_OF_DARK_DEMISE:
            case ELECTROMAGNETIC_BAGWORM:
            case 0x13ea:
            case CREATURE_SWAP:
            case MYSTIC_BOX:
            case 0x143a:
            case DARK_NECROFEAR:
            case 0x14b8:
            case 0x14cd:
            case 0x14ce:
            case ENEMY_CONTROLLER:
            case FALLING_DOWN:
            case 0x17e0:
            case 0x1877:
            case 0x18b5:
            case 0x18bf:
            case 0x18c0:
            case 0x18c1:
            case 0x18c2:
            case 0x18c6:
            case CHTHONIAN_POLYMER:
            case 0x19c0:
            case 0x1b41:
            case 0x1b42:
            case 0x1b43:
                controller = node->value & 1;
                break;
            case OWNERS_SEAL:
                controller = baseController;
                break;
            case SHIEN_S_SPY:
                controller = 1 - (node->value & 1);
                break;
            }
            break;
        case 10: {
            /* A card attached to this one: its slot is in effectId. */
            int sourcePlayer;
            short sourceSlot;
            char *source;

            if (keptOnly) {
                break;
            }
            sourceSlot = (u8)((u16)effectId >> 8);
            slotOffset = SLOT_OFFSET(sourceSlot);
            sourcePlayer = effectId & 0xff;
            source = ROW_BYTES(sourcePlayer);
            if (((Ov002CardWord *)(source + 0x30 + slotOffset))->id &&
                    CURSOR_SLOT(source + slotOffset).faceUp &&
                    !((CURSOR_SLOT(source + slotOffset).flags >> 6) & 1)) {
                if ((immunity & ((player != sourcePlayer) + 1)) > 0) {
                    if (Card_GetType(((Ov002CardWord *)(source + 0x30 + slotOffset))->id) !=
                            CARD_TYPE_TRAP) {
                        break;
                    }
                }
                switch (((Ov002CardWord *)(source + 0x30 + slotOffset))->id) {
                case SNATCH_STEAL:
                case DARK_NECROFEAR:
                case FALLING_DOWN:
                case 0x1877:
                    baseController = sourcePlayer;
                    controller = sourcePlayer;
                    break;
                case 0x13ea:
                    baseController = CURSOR_SLOT(source + slotOffset).counter;
                    controller = baseController;
                    break;
                }
            }
            break;
        }
        case 6:
        case 7: {
            int sourcePlayer;
            int sourceSlot;

            if (keptOnly) {
                break;
            }
            sourcePlayer = effectId & 0xff;
            sourceSlot = (u8)((u16)effectId >> 8);
            if (SLOT(sourcePlayer, sourceSlot).card.id && SLOT(sourcePlayer, sourceSlot).faceUp &&
                    !((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) {
                switch (Ov002_GetSlotCardId(sourcePlayer, sourceSlot)) {
                case 0x18bf:
                case 0x18c0:
                case 0x18c1:
                case 0x18c2:
                    if (Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(
                            Ov002_GetSlotCardId(sourcePlayer, sourceSlot)))) {
                        baseController = node->value & 1;
                        controller = baseController;
                    }
                    break;
                case 0x1a9c:
                    if (!Ov002_IsUnaffectedByTrap(player, slot, player != sourcePlayer)) {
                        baseController = sourcePlayer;
                        controller = sourcePlayer;
                    }
                    break;
                }
            }
            break;
        }
        }
    }
    return controller;
}
