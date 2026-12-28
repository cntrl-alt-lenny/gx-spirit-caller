#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_FindFreeSpellZone(int player);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int player, int amount);
extern int Ov002_PlaceDeckCardById(int player, int cardId, int slot);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);

/* Places the next Spirit Message from the hand or the deck. The slot's counter says how many are
 * out. If neither has it, the player shows the hand and the deck. */
int Ov002_ResolveDestinyBoard(Ov002Effect *effect) {
    int player = effect->player, slot = effect->slot;
    int freeSlot = Ov002_FindFreeSpellZone(player);
    int placed = DUEL.players[player & 1].slots[slot].counter;
    int messageId, copy;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != COPY(DUEL.players[effect->player & 1].slots[effect->slot].card)) {
        return 0;
    }
    if (effect->category == 0) {
        Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_SHOW_DESTINY_BOARD_LETTER), 0, effect->slot, 0);
        return 0;
    }
    switch (placed) {
    case 0:
        messageId = SPIRIT_MESSAGE_I;
        break;
    case 1:
        messageId = SPIRIT_MESSAGE_N;
        break;
    case 2:
        messageId = SPIRIT_MESSAGE_A;
        break;
    case 3:
        messageId = SPIRIT_MESSAGE_L;
        break;
    default:
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, messageId) == 0) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 0x78;
        } else {
            Ov002_ShowPrompt(player, 0xf6);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, messageId);
        return 0x7e;
    case 0x7e:
        switch (Ov002_GetChosenListArea()) {
        case HAND:
            return 0x7d;
        case DECK:
            return 0x7c;
        default:
            return 0;
        }
    case 0x7d:
        card = Ov002_GetChosenListCard();
        copy = Ov002_GetChosenListCard()->index * 2 + card->player;
        Ov002_QueueSetSlotCounter(player, slot, placed + 1);
        Ov002_QueueMoveCopyToSlot(player, HAND, copy, player, freeSlot, 1, 0);
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_SHOW_DESTINY_BOARD_LETTER), (u16)(placed + 1), (u16)freeSlot, 0);
        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, GRAVEROBBER, copy)) {
            Ov002_QueueShowCardEffect(player, GRAVEROBBER);
            Ov002_DealEffectDamage(effect, player, 2000);
        }
        if (placed != 3) {
            Ov002_QueueDeckShuffle(player);
        }
        return 0;
    case 0x7c:
        Ov002_QueueSetSlotCounter(player, slot, placed + 1);
        Ov002_PlaceDeckCardById(player, (u16)messageId, freeSlot);
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_SHOW_DESTINY_BOARD_LETTER), (u16)(placed + 1), (u16)freeSlot, 0);
        if (placed != 3) {
            Ov002_QueueDeckShuffle(player);
        }
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(player, 1);
        return 0x77;
    case 0x77:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(player, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
