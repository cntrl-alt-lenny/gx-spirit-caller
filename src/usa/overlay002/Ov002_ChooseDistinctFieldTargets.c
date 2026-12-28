#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_CopyDialogText(char *destination, unsigned int text);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* Pick two different cards on the field as targets, or for 0x18f8 as many as its counter. */
int Ov002_ChooseDistinctFieldTargets(Ov002Effect *effect) {
    char text[256];
    int count = 2;

    if (effect->id == 0x18f8) {
        count = SLOT(effect->player, effect->slot).counter;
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
            Ov002_CopyDialogText(text, 0x69);
            break;
        case GREENKAPPA:
        case 0x18f8:
            Ov002_FormatDialogNumber(text, (const char *)0x71, count);
            break;
        case XING_ZHEN_HU:
            Ov002_FormatDialogNumber(text, (const char *)MSG_PICK_COUNT, count);
            break;
        case 0x17ea:
            Ov002_FormatDialogNumber(text, (const char *)MSG_DESTROY_MONSTER, count);
            break;
        case ICARUS_ATTACK:
            Ov002_CopyDialogText(text, MSG_DESTROY_CARD);
            break;
        }
        Ov002_ShowPrompt(effect->player, (int)text);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, Ov002_FitsUnchosenSlot);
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
