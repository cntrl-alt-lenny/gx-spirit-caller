#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsUnchosenSlot(void *, int, int);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_CopyDialogText(void *destination, unsigned int text);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_ChooseDistinctFieldTargets(Ov002Effect *effect) {
    char buf[256];
    int count = 2;

    if (effect->id == 0x18f8) {
        count = DUEL.players[effect->player & 1].slots[effect->slot].counter;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountFittingSlots(effect) < count) {
            return 1;
        }
        EFFECTS.choiceState++;
        return 0;
    case 1:
        switch (effect->id) {
        case 0x1147:
            Ov002_CopyDialogText(buf, 0x69);
            break;
        case GREENKAPPA:
        case 0x18f8:
            Ov002_FormatDialogNumber(buf, (const char *)0x71, count);
            break;
        case XING_ZHEN_HU:
            Ov002_FormatDialogNumber(buf, (const char *)MSG_PICK_COUNT, count);
            break;
        case 0x17ea:
            Ov002_FormatDialogNumber(buf, (const char *)MSG_DESTROY_MONSTER, count);
            break;
        case ICARUS_ATTACK:
            Ov002_CopyDialogText(buf, MSG_DESTROY_CARD);
            break;
        }
        Ov002_ShowPrompt(effect->player, (int)buf);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
    case 4:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            if (count <= effect->targetCount) {
                return 1;
            }
            EFFECTS.choiceState = 3;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    }
    return 1;
}
