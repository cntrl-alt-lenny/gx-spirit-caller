#include "../game/ov002_effect_steps.h"

extern int Card_IsLvMonster(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* An empty list opens the hand and offers the opponent a look at the deck.
 * Then close the hand and shuffle. */
int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;
    int summonFlags;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        if (effect->id == LEVEL_UP) {
            if (Ov002_GetCardListArgument(effect) == 0) {
                return 0;
            }
        }
        if (Ov002_ListCards(player, effect->id, Ov002_GetCardListArgument(effect)) == 0) {
            Ov002_ShowPrompt(player, MSG_NO_SUMMON);
            return 0x78;
        }
        Ov002_ShowPrompt(player, MSG_SUMMON_MONSTERS);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, Ov002_GetCardListArgument(effect));
        return 0x7e;
    case 0x7e:
        summonFlags = 0;
        switch (effect->id) {
        case ELEGANT_EGOTIST:
            if ((Ov002_GetChosenListCard()->id) == HARPIE_LADY_SISTERS) {
                summonFlags = 1;
            }
            break;
        case 0x1529:
        case 0x1642:
        case 0x165a:
        case 0x167d:
        case THE_FIRST_SARCOPHAGUS:
        case 0x17c9:
        case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
        case ARMED_DRAGON_LV5:
        case SILENT_SWORDSMAN_LV5:
        case SILENT_MAGICIAN_LV4:
        case 0x187e:
        case 0x18a3:
        case TRANSCENDENT_WINGS:
        case BONDING_H2O:
        case PHOTON_GENERATOR_UNIT:
        case 0x19b5:
        case 0x19d8:
            summonFlags = 1;
            break;
        }
        if (player == DUEL_INFO.localPlayer) {
            if (Card_IsLvMonster(Ov002_GetChosenListCard()->id) != 0) {
                Ov002_AddToDuelRecord(0x32, 1);
            }
        }
        EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(player);
        Ov002_StartSpecialSummonAskPosition(player, Ov002_GetChosenListCard(), 1,
                (unsigned short)summonFlags |
                (effect->id << 16));
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(player);
        return 1;
    case 0x78:
        Ov002_QueueSetHandOpen(player, 1);
        return 0x77;
    case 0x77:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(player, 0);
        return 0x75;
    case 0x75:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
