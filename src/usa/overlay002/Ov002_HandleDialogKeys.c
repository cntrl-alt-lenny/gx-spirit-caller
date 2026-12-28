struct Ov002ActionMenu;
#include "../game/ov002_dialog.h"

typedef struct { char pad[0x52]; unsigned short held, pressed, repeat; } Input;
typedef struct {
    char pad[0xe64];
    unsigned int low:1;
    unsigned int flag:1;
    unsigned int rest:30;
} Flags;
extern Input gKeys;
extern Flags gSharedState;
extern struct Ov002ActionMenu gOv002_ActionMenu;
extern struct { char pad[0xd0]; int state; } gOv002_DuelScene;
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_GetCardListCount(void);
extern void Ov002_PressDialogButton(Ov002DialogButton *button);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern void Ov002_HandleCardListKeys(Ov002Dialog *dialog);
extern void Ov002_ToggleCardText(struct Ov002ActionMenu *menu);

void Ov002_HandleDialogKeys(Ov002Dialog *dialog) {
    int oldSelection, oldIndex;

    if (dialog->mode < 0) {
        Ov002_HandleCardListKeys(dialog);
        return;
    }
    oldIndex = dialog->index;
    oldSelection = dialog->selection;
    if ((gKeys.pressed & 1) || gSharedState.flag) {
        if (oldSelection < 0) {
            return;
        }
        if (dialog->cycleChoices && !Ov002_IsDialogChoiceEnabled(dialog, oldIndex)) {
            return;
        }
        Ov002_PressDialogButton(&dialog->buttons[dialog->selection]);
        return;
    }
    if (gKeys.pressed & 2) {
        if (dialog->cancel < 0) {
            return;
        }
        if (dialog->cycleChoices && !Ov002_IsDialogChoiceEnabled(dialog, oldIndex)) {
            return;
        }
        {
            int cancel = dialog->cancel;
            Ov002DialogButton *button = &dialog->buttons[cancel];
            dialog->selection = cancel;
            Ov002_PressDialogButton(button);
        }
        return;
    }
    if (gKeys.pressed & 0x400) {
        Ov002_ToggleCardText(&gOv002_ActionMenu);
        gOv002_DuelScene.state = 2;
        return;
    }
    if (gKeys.repeat & 0x20) {
        if (dialog->mode < 0) {
            switch (dialog->cursor) {
            case 0:
                if (oldIndex != 0) {
                    dialog->index = oldIndex - 1;
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                }
                break;
            case 1:
                if (oldSelection != 0) {
                    dialog->selection = oldSelection - 1;
                }
                break;
            }
        } else {
            if (dialog->cycleChoices) {
                Ov002_PressDialogButton(&dialog->buttons[0]);
                return;
            }
            if (oldSelection < 0) {
                dialog->selection = -(dialog->options == 0);
            } else {
                dialog->selection = (oldSelection + dialog->options - 1) % dialog->options;
            }
        }
    } else if (gKeys.repeat & 0x10) {
        if (dialog->mode < 0) {
            switch (dialog->cursor) {
            case 0:
                if (dialog->index < Ov002_GetCardListCount() - 1) {
                    dialog->index++;
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                }
                break;
            case 1:
                if (oldSelection < dialog->options) {
                    dialog->selection = oldSelection + 1;
                }
                break;
            }
        } else {
            if (dialog->cycleChoices) {
                Ov002_PressDialogButton(&dialog->buttons[2]);
                return;
            }
            if (oldSelection < 0) {
                dialog->selection = -(dialog->options == 0);
            } else {
                dialog->selection = (oldSelection + 1) % dialog->options;
            }
        }
    } else if (dialog->mode == PROMPT_TYPE) {
        if (gKeys.repeat & 0xc0) {
            dialog->index = (oldIndex + dialog->count / 2) % dialog->count;
            Ov002_DrawDialogChoice(dialog, dialog->index);
        }
    } else if (dialog->mode == PROMPT_RESULT) {
        if (gKeys.held & 0x40) {
            dialog->index = oldIndex = 1;
        }
        if (gKeys.held & 0x80) {
            dialog->index = oldIndex = 2;
        }
    }
    if (oldIndex != dialog->index || oldSelection != dialog->selection) {
        if (dialog->mode == PROMPT_OPTIONS) {
            Sound_PlayEffect(0x48, -1, 0, 3);
        } else {
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    }
}
