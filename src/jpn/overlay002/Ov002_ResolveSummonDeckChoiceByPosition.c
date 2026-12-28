#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveSummonDeckChoiceByPosition(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(player) == 0) {
            return 0;
        }
        if (effect->id == APPRENTICE_MAGICIAN) {
            if (Ov002_LacksPlayerEffect1A1B(player) == 0) {
                return 0;
            }
        }
        if (Ov002_ListCards(player, effect->id, Ov002_GetCardListArgument(effect)) != 0) {
            return 0x7f;
        }
        Ov002_ShowPrompt(player, MSG_NO_DECK_TARGET);
        return 0x7b;
    case 0x7f:
        switch (effect->id) {
        case MAGICAL_LABYRINTH:
        case 0x14ba:
        case 0x14dd:
        case 0x15b6:
        case HYDROGEDDON:
        case 0x1b25:
            CARD_LIST.chosen = 0;
            return 0x7c;
        }
        Ov002_ShowPrompt(player, MSG_SUMMON_FROM_DECK);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, Ov002_GetCardListArgument(effect));
        return 0x7c;
    case 0x7c: {
        int id = effect->id;
        switch (id) {
        case MAGICAL_LABYRINTH:
            Ov002_StartSpecialSummonAskPosition(player, Ov002_GetChosenListCard(), 1, (id << 16) |
                    1);
            break;
        case 0x14ba:
        case 0x14dd:
        case PYRAMID_TURTLE:
        case 0x1585:
        case 0x15b6:
        case 0x17e5:
        case MASKED_DRAGON:
        case 0x1900:
        case HYDROGEDDON:
        case HERO_FLASH:
        case BABYCERASAURUS:
        case 0x1b25:
            Ov002_StartSpecialSummonAskPosition(player, Ov002_GetChosenListCard(), 1, id << 16);
            break;
        case APPRENTICE_MAGICIAN:
            Ov002_StartSpecialSummon(player, Ov002_GetChosenListCard(), 0, SUMMON_DEFENCE, 0);
            break;
        default:
            Ov002_StartSpecialSummon(player, Ov002_GetChosenListCard(), 1, SUMMON_ATTACK, 0);
            break;
        }
    }
        return 0x78;
    case 0x7b:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x78;
    case 0x78:
        Ov002_QueueDeckShuffle(player);
        return 0x64;
    default:
        return 0;
    }
}
