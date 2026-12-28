#include "../game/ov002_effect_steps.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, Ov002SlotTest test);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);

/* The first two targets hold a mask of chosen slots per player, the third counts them. At the end
 * the first target takes the count. */
int Ov002_StartEmergencyProvisions(Ov002Effect *self, Ov002Effect *other) {
    int row, index, extra;

    switch (EFFECTS.startState) {
    case 0:
        self->targets[1] = 0;
        self->targets[0] = 0;
        self->targets[2] = 0;
        Ov002_ShowPrompt(self->player, MSG_SEND_TO_GRAVE);
        EFFECTS.startState++;
        /* fall through */
    case 1:
        if (gOv002_PlayerTypes[self->player] == 1 && self->player == other->player &&
                Ov002_EffectFitsSlot(self, other->player, other->slot)) {
            gOv002_Duel.selectionPlayer = self->player;
            Ov002_RecordSelectedAction(other->player, other->slot, 0, 0xb);
            EFFECTS.startState++;
            return 0;
        }
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsUnmarkedSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            row = gOv002_Duel.selectedPlayer;
            index = gOv002_Duel.selectedArea;
            extra = gOv002_Duel.selectedIndex;
            self->targets[2]++;
            index += extra;
            self->targets[row] |= 1 << index;
            if (gOv002_PlayerTypes[self->player] == 1) {
                EFFECTS.startState++;
                return 0;
            }
            if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) {
                EFFECTS.startState++;
                return 0;
            }
            EFFECTS.startState--;
            return 0;
        }
        if (self->targets[2] == 0) {
            EFFECTS.startState = 0;
            return 0;
        }
        EFFECTS.startState++;
        return 0;
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)self,
                self->targets[0] | (self->targets[1] << 16));
        self->targets[0] = self->targets[2];
        EFFECTS.startState++;
        return 0;
    }
    return 1;
}
