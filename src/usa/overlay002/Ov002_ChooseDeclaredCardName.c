#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

int Ov002_ChooseDeclaredCardName(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_DECLARE_NAME);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        switch (effect->id) {
        case PROHIBITION:
            Ov002_OpenCardList(effect->player, LIST_DECLARE, effect->id, 0);
            break;
        case DARK_DESIGNATOR:
            Ov002_OpenCardList(effect->player, DIALOG_DECLARE_MONSTER, effect->id, 0);
            break;
        case 0x15de:
        case ARCHFIENDS_OATH:
        case D_D_DESIGNATOR:
        case MIND_CRUSH:
            Ov002_OpenCardList(effect->player, DIALOG_DECLARE_NON_FUSION, effect->id, 0);
            break;
        }
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_AppendEffectChoice(effect, (u16)TURN.dialogResult);
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[0]);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        Ov002_RequestShowSelection(1 - effect->player, effect->id, effect->targets[0]);
        return 1;
    default:
        return 1;
    }
}
