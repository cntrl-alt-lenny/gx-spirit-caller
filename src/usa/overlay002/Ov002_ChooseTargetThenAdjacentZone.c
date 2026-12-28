#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_turn.h"

extern void Ov002_QueueShowTargetZone(int player, int area);
extern int Ov002_FitsZoneBesideFirstTarget(Ov002Effect *effect, int player, int slot);

extern int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, Ov002Effect *context);
extern int Ov002_IsTargetPicked(void);

/* Choose a monster on the field, then a zone beside it. */
int Ov002_ChooseTargetThenAdjacentZone(Ov002Effect *effect, Ov002Effect *context) {
    switch (EFFECTS.choiceState) {
    case 0:
    case 1:
        if (Ov002_ChoosePlayerFieldTarget(effect, context) != 0) {
            EFFECTS.choiceState = 10;
        }
        return 0;
    case 10:
        Ov002_ShowPrompt(effect->player, MSG_MOVE_ZONE);
        Ov002_StartSlotSelection(effect->player, effect->id,
                (int)Ov002_FitsZoneBesideFirstTarget);
        EFFECTS.choiceState = EFFECTS.choiceState + 1;
        return 0;
    case 11:
        if (Ov002_IsTargetPicked() != 0) {
            int area = TURN.selectedArea;
            int index = TURN.selectedIndex;
            unsigned int player = TURN.selectedPlayer;
            unsigned int slot = area + index;
            Ov002_QueueShowTargetZone(player, slot);
            Ov002_AppendEffectChoice(effect,
                    (unsigned short)((unsigned char)player | ((unsigned char)slot << 8)));
            EFFECTS.choiceState = EFFECTS.choiceState + 1;
            return 0;
        }
        EFFECTS.choiceState = EFFECTS.choiceState - 1;
        return 0;
    }
    return 1;
}
