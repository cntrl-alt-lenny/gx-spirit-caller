#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveChooseGraveRecoveryOrReturn(Ov002Effect *effect) {
    int player;
    Ov002CardWord *row;
    if (effect->category != OFF_FIELD_TRIGGER) {
        player = effect->player ^ effect->swapPlayer;
        Ov002_AddPlayerEffect(player, effect->id, 1, 0);
        Ov002_ShowPrompt(player, MSG_ACTIVATE_FROM_GRAVE);
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        switch (effect->id) {
        case 0x1449:
        case 0x144c:
            Ov002_ShowPrompt(effect->player, MSG_MONSTER_TO_DECK);
            break;
        case 0x1452:
            Ov002_ShowPrompt(effect->player, MSG_CARD_TO_DECK);
            break;
        case THE_FORGIVING_MAIDEN:
            Ov002_ShowPrompt(effect->player, MSG_MONSTER_TO_HAND);
            break;
        }
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        switch (effect->id) {
        case 0x1449:
            row = Ov002_GetChosenListCard();
            Ov002_QueueMoveCopyGraveToDeck(effect->player,
                    Ov002_GetChosenListCard()->index * 2 + row->player, 1);
            break;
        case 0x144c:
        case 0x1452:
            row = Ov002_GetChosenListCard();
            Ov002_QueueMoveCopyGraveToDeck(effect->player,
                    Ov002_GetChosenListCard()->index * 2 + row->player, 0);
            break;
        case THE_FORGIVING_MAIDEN:
            Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov002_GetChosenListCard());
            break;
        }
        return 0;
    }
    return 0;
}
