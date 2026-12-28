#include "../game/ov002_list.h"
#include "game/card_ids.h"

enum {
    PAINFUL_CHOICE = 0x132f,
    CHOSEN_ONE = 0x13ed,
    SOUL_DEMOLITION = 0x14c2,
    DE_SPELL_GERM_WEAPON = 0x14ee,
    ARSENAL_ROBBER = 0x166b,
    DIMENSION_FUSION = 0x1712,
    ABYSSAL_DESIGNATOR = 0x17f4,
    MAGICIAN_S_CIRCLE = 0x1818
};

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

/* Multiple picks return a count and up to seven copy keys. A single pick returns ID and copy. */
int Ov002_RunCardListChoiceRequest(int player, int effectId) {
    int argument = DUEL.requestValues[1];
    int count;
    int i;
    Ov002CardWord *ordered;
    Ov002CardWord *chosen;
    switch (DUEL.requestState) {
    case 0:
        switch (effectId) {
        case PAINFUL_CHOICE:
        case CHOSEN_ONE:
        case JADE_INSECT_WHISTLE:
        case ABYSSAL_DESIGNATOR:
            Ov002_ShowPrompt(player, 0xf6);
            break;
        case DE_SPELL_GERM_WEAPON:
        case VAMPIRE_LORD:
        case DARK_SCORPION_BURGLARS:
        case ARSENAL_ROBBER:
        case 0x1746:
            if (Ov002_CountListableCards(player, effectId, argument) == 0) {
                Ov002_ShowPrompt(player, MSG_NO_DECK_TARGET);
                DUEL.replyValues[0] = 0;
                DUEL.replyValues[1] = 0;
                return 1;
            }
            Ov002_ShowPrompt(player, 0x121);
            break;
        case 0x1616:
            Ov002_ShowPrompt(player, MSG_LIST_TARGET);
            break;
        case DIMENSION_FUSION:
        case MAGICIAN_S_CIRCLE:
        case INFERNO_RECKLESS_SUMMON:
            Ov002_ShowPrompt(player, MSG_SUMMON_MONSTERS);
            break;
        case 0x1796:
            Ov002_ShowPrompt(player, 0x16);
            break;
        case SOUL_DEMOLITION:
        case 0x19c0:
            Ov002_ShowPrompt(player, MSG_REMOVE_FROM_GRAVE);
            break;
        }
        DUEL.requestState++;
        return 0;
    case 1:
        switch (effectId) {
        case PAINFUL_CHOICE:
        case SOUL_DEMOLITION:
        case JADE_INSECT_WHISTLE:
        case 0x1796:
        case MAGICIAN_S_CIRCLE:
        case 0x19c0:
            Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effectId, 1);
            break;
        case CHOSEN_ONE:
            Ov002_OpenCardList(player, LIST_HIDDEN, effectId, 0);
            break;
        case DE_SPELL_GERM_WEAPON:
        case DIMENSION_FUSION:
            if (argument >= 0x20) {
                argument = 0x20;
            }
            Ov002_OpenCardList(player, argument + LIST_CHOOSE_ONE, effectId, 0);
            break;
        case 0x15dd:
            if (argument >= 0x20) {
                argument = 0x20;
            }
            Ov002_OpenCardList(player, argument + LIST_ADJUSTED_BASE, effectId, 0);
            break;
        case VAMPIRE_LORD:
        case DARK_SCORPION_BURGLARS:
        case 0x1616:
        case ARSENAL_ROBBER:
        case 0x1746:
        case ABYSSAL_DESIGNATOR:
            Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effectId, argument);
            break;
        case INFERNO_RECKLESS_SUMMON:
            count = Ov002_CountListableCards(player, effectId, argument);
            if (count >= Ov002_CountFreeMonsterZones(player)) {
                count = Ov002_CountFreeMonsterZones(player);
            }
            if (count >= 0x20) {
                count = 0x20;
            }
            Ov002_OpenCardList(player, count + LIST_CHOOSE_ONE, effectId, argument);
            break;
        }
        DUEL.requestState++;
        return 0;
    case 2:
        switch (effectId) {
        case DE_SPELL_GERM_WEAPON:
        case 0x15dd:
        case DIMENSION_FUSION:
        case INFERNO_RECKLESS_SUMMON:
            count = DUEL.dialogResult;
            if ((u32)count > 7) {
                count = 7;
            }
            DUEL.replyValues[0] = count;
            for (i = 0; i < DUEL.replyValues[0]; i++) {
                ordered = Ov002_GetListCardByOrder(i + 1);
                DUEL.replyValues[i + 1] =
                        ((Ov002_GetListCardByOrder(i + 1))->index << 1) + (ordered)->player;
            }
            return 1;
        default:
            DUEL.replyValues[0] = (Ov002_GetChosenListCard())->id;
            chosen = Ov002_GetChosenListCard();
            DUEL.replyValues[1] = ((Ov002_GetChosenListCard())->index << 1) + (chosen)->player;
            return 1;
        }
    }
    return 0;
}
