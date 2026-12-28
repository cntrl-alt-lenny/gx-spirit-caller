#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetIcon(int id);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveSetSpellFromDeck(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_ListCards(effect->player, effect->id, 0)) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 120;
        } else {
            Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
            return 127;
        }
    case 127:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 126;
    case 126: {
        Ov002CardWord *key;
        if (Card_GetIcon(Ov002_GetChosenListCard()->id) == 2) {
            Ov002_DestroySlotByCardId(effect->player, FIELD_SLOT, 0, 0);
            EFFECTS.targetIndex = 10;
        } else {
            EFFECTS.targetIndex = Ov002_FindFreeSpellZone(effect->player);
        }
        key = Ov002_GetChosenListCard();
        Ov002_QueueMoveCopyToSlot(effect->player, DECK, Ov002_GetChosenListCard()->index *
                2 + key->player, effect->player, EFFECTS.targetIndex, 0, 0);
        return 125;
    }
    case 125:
        Ov002_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, effect->id, 1, 0);
        Ov002_QueueFlipCardDisplay(effect->player, EFFECTS.targetIndex, 1);
        Ov002_QueueSendCardId(effect->player, Ov002_GetChosenListCard()->id);
        Ov002_QueueWait(30);
        Ov002_QueueFlipCardDisplay(effect->player, EFFECTS.targetIndex, 0);
        return 100;
    case 120:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
