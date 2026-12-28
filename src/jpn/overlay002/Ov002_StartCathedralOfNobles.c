#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTargetPicked(void);
extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_StartCathedralOfNobles(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            EFFECTS.startState++;
            return 0;
        } else {
            EFFECTS.startState--;
            return 0;
        }
    case 2: {
        int index, area, player;
        player = DUEL.selectedPlayer;
        area = DUEL.selectedArea;
        index = DUEL.selectedIndex;
        Ov002_BeginEventGroup();
        Ov002_SendSlotWithoutSourceId(effect, player, area + index);
        Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
        Ov002_EndEventGroup();
        return 1;
    }
    }
    return 1;
}
