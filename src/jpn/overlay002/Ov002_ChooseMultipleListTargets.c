#include "../game/ov002_effect_steps.h"

/* A two-bit field keeps the original code for the selection limit. */
typedef struct {
    u32 : 18;
    u32 count : 2;
    u32 : 12;
} TargetLimit;

extern void Ov002_SelectListCardByOrder(int order);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_ChooseMultipleListTargets(Ov002Effect *effect, Ov002Effect *previous) {
    char prompt[256];
    int listMode;
    int message = MSG_ADD_MONSTER;
    Ov002CardWord *chosen;
    int limitOrArea;

    switch (effect->id) {
    case BACKUP_SOLDIER:
        listMode = 0x2a;
        break;
    case 0x156a:
        message = MSG_SUMMON_MONSTERS;
        listMode = 8;
        break;
    case 0x148b:
    case SALVAGE:
    case DARK_FACTORY_OF_MASS_PRODUCTION:
    case 0x1974:
    case 0x1a26:
        listMode = 8;
        break;
    case MIRACLE_DIG:
        message = MSG_RETURN_TO_GRAVE;
        listMode = 9;
        break;
    case 0x14e7:
    case HIDDEN_BOOK_OF_SPELL:
        message = MSG_CARD_TO_DECK;
        listMode = 8;
        break;
    case RAY_OF_HOPE:
    case THE_GRAVEYARD_IN_THE_FOURTH_DIMENSION:
        message = MSG_MONSTER_TO_DECK;
        listMode = 8;
        break;
    case PRIMAL_SEED:
        message = MSG_PICK_COUNT;
        listMode = 8;
        break;
    case SPIRIT_OF_THE_PHARAOH:
        limitOrArea = Ov002_CountFreeMonsterZones(effect->player) > 4 ? 4 :
                Ov002_CountFreeMonsterZones(effect->player);
        message = MSG_SUMMON_MONSTERS;
        listMode = (limitOrArea >= 32 ? 32 : limitOrArea) + LIST_ADJUSTED_BASE;
        break;
    case 0x1864:
        listMode = (((TargetLimit *)&effect->value)->count >= 32 ? 32 :
                ((TargetLimit *)&effect->value)->count) + 6;
        break;
    case POT_OF_AVARICE:
        message = MSG_MONSTER_TO_DECK;
        listMode = 0xb;
        break;
    case BURIAL_FROM_A_DIFFERENT_DIMENSION:
        message = MSG_RETURN_TO_GRAVE;
        listMode = 0x2a;
        break;
    case RETURN_SOUL:
        message = MSG_MONSTER_TO_DECK;
        listMode = 0x2a;
        break;
    case 0x1b62:
        message = MSG_CARD_TO_DECK;
        listMode = 8;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (listMode >= 6 && listMode <= LIST_FIXED_ALL) {
            if (Ov002_CountListableCards(effect->player, effect->id, 0) < listMode - 6) {
                return 1;
            }
        }
        if (!Ov002_CanActivateEffect(effect, previous)) {
            return 1;
        }
        Ov002_FormatDialogNumber(prompt, (const char *)message, listMode - 6);
        Ov002_ShowPrompt(effect->player, (int)prompt);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, listMode, effect->id, 0);
        EFFECTS.choiceState++;
        EFFECTS.handlerState = 0;
        return 0;
    case 2:
        if ((u32)EFFECTS.handlerState++< (u32)TURN.dialogResult) {
            chosen = Ov002_GetListCardByOrder(EFFECTS.handlerState);
            Ov002_SelectListCardByOrder(EFFECTS.handlerState);
            limitOrArea = Ov002_GetChosenListArea();
            Ov002_AddListTarget(effect, chosen->player, limitOrArea, COPY_AT(chosen));
            return 0;
        }
        EFFECTS.choiceState++;
        return 0;
    default:
        return 1;
    }
}
