#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueShowTargetZone(int player, int area);
extern int Ov002_FitsAdjacentFreeMonsterZone(Ov002Effect *obj, int a, int b);
extern int Ov002_IsTargetPicked(void);

int Ov002_ChooseAdjacentFreeMonsterZone(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_MOVE_ZONE);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsAdjacentFreeMonsterZone);
        EFFECTS.choiceState = EFFECTS.choiceState + 1;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int area = TURN.selectedArea;
            int index = TURN.selectedIndex;
            unsigned int player = TURN.selectedPlayer;
            unsigned int slot = area + index;
            Ov002_QueueShowTargetZone(player, slot);
            Ov002_AppendEffectChoice(effect, (unsigned short)((unsigned char)player |
                    ((unsigned char)slot << 8)));
            EFFECTS.choiceState = EFFECTS.choiceState + 1;
            return 0;
        }
        EFFECTS.choiceState = EFFECTS.choiceState - 1;
        return 0;
    }
    return 1;
}
