#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveDarkScorpionMeanaeTheThorn(Ov002Effect *effect) {
    int option = effect->targets[2];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, option) == 0) {
            if (option != 1) {
                return 0;
            }
            Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
            return 0x78;
        }
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, option);
        return 0x7f;
    case 0x7f:
        if (option == 1) {
            Ov002_AddDeckCardToHand(effect->player, Ov002_GetChosenListCard());
            return 0x64;
        }
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov002_GetChosenListCard());
        return 0;
    case 0x78:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
