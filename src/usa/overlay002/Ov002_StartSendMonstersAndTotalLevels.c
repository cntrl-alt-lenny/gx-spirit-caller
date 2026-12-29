#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

/* The first two targets hold a mask of chosen slots per player, the third the sum of the Levels. */
int Ov002_StartSendMonstersAndTotalLevels(Ov002Effect *effect) {
    int player, slot;

    switch (EFFECTS.startState) {
    case 0:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        effect->targets[2] = 0;
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        EFFECTS.startState++;
        /* fall through */
    case 1:
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsUnmarkedSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = gOv002_Duel.selectedPlayer;
            slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            effect->targets[2] += Ov002_GetSlotLevel(player, slot);
            effect->targets[player] |= 1 << slot;
            if (Ov002_CountSlotsWhere(effect, Ov002_EffectFitsUnmarkedSlot) == 0) {
                EFFECTS.startState++;
                return 0;
            } else {
                EFFECTS.startState--;
                return 0;
            }
        } else {
            if (effect->targets[2] == 0) {
                EFFECTS.startState = 0;
                return 0;
            }
            EFFECTS.startState++;
            return 0;
        }
    case 3:
        Ov002_SendSlotsWithoutSourceId(effect,
                effect->targets[0] | (effect->targets[1] << 16));
        EFFECTS.startState++;
        return 0;
    }
    return 1;
}
