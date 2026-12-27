#include "../game/ov002_effect_steps.h"

extern Ov002CardWord *Ov002_GetListCardByOrder(int order);

int Ov002_ChooseGraveRemovalTargets(Ov002Effect *effect) {
    int limit = 0;
    u32 i;
    struct Bits { u32 low : 13;
    u32 side : 1;
    u32 gap : 8;
    u32 slot : 8;
    u32 rest : 2;
    } * value;
    switch (effect->id) {
    case GRAVEDIGGER_GHOUL:
    case KYCOO_THE_GHOST_DESTROYER:
        limit = 2;
        break;
    case SOUL_RELEASE:
    case WHITE_HORNS_D:
        limit = 5;
        break;
    case DISAPPEAR:
    case 0x1b44:
        limit = 1;
        break;
    case 0x183c:
        limit = 3;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 1;
        }
        DUEL.dialogResult = 1;
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        EFFECTS.handlerState = 0;
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_OpenCardList(effect->player, (limit < 32 ? limit : 32) + LIST_ADJUSTED_BASE,
                effect->id, 0);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        for (i = 0; i < DUEL.dialogResult; i++) {
            value = (struct Bits *)Ov002_GetListCardByOrder(i + 1);
            Ov002_AddListTarget(effect, value->side, GRAVE, value->slot * 2 + value->side);
        }
        return 1;
    }
    return 1;
}
