#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern int Ov002_AddDeckCardToHand(int, void *);
extern void func_ov002_0226af64(int player);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveAddDeckChoiceToHand(Ov002Effect *effect, int unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (*(int *)(data_ov002_022cf09c + (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
            return 0;
        }
        if (Ov002_ListCards(player, effect->id, Ov002_GetCardListArgument(effect)) == 0) {
            Ov002_ShowPrompt(player, MSG_NOTHING_TO_ADD);
            return 0x78;
        } else {
            Ov002_ShowPrompt(player, MSG_ADD_FROM_DECK);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, Ov002_GetCardListArgument(effect));
        return 0x7d;
    case 0x7d:
        Ov002_AddDeckCardToHand(player, Ov002_GetChosenListCard());
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1 - player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
