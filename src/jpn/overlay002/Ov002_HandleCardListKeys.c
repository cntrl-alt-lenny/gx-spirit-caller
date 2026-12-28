struct Ov002ActionMenu;
struct Ov002ListView;
#include "../game/ov002_list_view.h"

extern struct { char pad[0x54]; unsigned short pressed, repeat; } gKeys;
extern struct Ov002ActionMenu gOv002_ActionMenu;
extern struct { char pad[0xd0]; int state; } gOv002_DuelScene;
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetCardListCount(void);
extern void Ov002_PressDialogButton(Ov002DialogButton *button);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index);
extern void Ov002_SortCardList(Ov002Dialog *dialog, int mode);
extern void Ov002_ToggleCardText(struct Ov002ActionMenu *menu);

void Ov002_HandleCardListKeys(Ov002Dialog *dialog) {
    if (gKeys.pressed & 1) {
        switch (dialog->cursor) {
        case 0:
            if (Ov002_GetListSelectionLimit() > 1 || dialog->mode == -72) {
                dialog->selection = 1;
                if (Ov002_IsDialogChoiceEnabled(dialog, dialog->index)) {
                    Ov002_PressDialogButton(&dialog->buttons[dialog->selection]);
                }
            } else if (-dialog->mode > 5) {
                Ov002_PressDialogButton(&dialog->buttons[dialog->selection]);
            }
            break;
        case 1:
            if (dialog->selection >= 0 && Ov002_IsDialogChoiceEnabled(dialog, dialog->index)) {
                Ov002_PressDialogButton(&dialog->buttons[dialog->selection]);
            }
            break;
        default:
            Ov002_SortCardList(dialog, dialog->cursor - 2);
            dialog->cursor = 0;
            Sound_PlayEffect(0x3a, -1, 0, 1);
            break;
        }
    } else if (gKeys.pressed & 2) {
        if (dialog->cancel >= 0) {
            int i = dialog->cancel;
            dialog->selection = i;
            Ov002_PressDialogButton(&dialog->buttons[i]);
        }
        if (Ov002_GetListSelectionLimit() > 1 || dialog->mode == -72) {
            dialog->selection = 2;
            if (Ov002_IsDialogChoiceEnabled(dialog, dialog->index)) {
                Ov002_PressDialogButton(&dialog->buttons[dialog->selection]);
            }
        }
    } else if (gKeys.pressed & 0x400) {
        Ov002_ToggleCardText(&gOv002_ActionMenu);
        gOv002_DuelScene.state = 2;
    } else if (gKeys.pressed & 4) {
        Ov002_SortCardList(dialog, (dialog->sort + 1) % SORT_COUNT);
        Sound_PlayEffect(0x3a, -1, 0, 1);
    } else if (gKeys.repeat & 0x20) {
        switch (dialog->cursor) {
        case 0:
            if (--dialog->index < 0) {
                dialog->index = Ov002_GetCardListCount() - 1;
            }
            Ov002_DrawDialogChoice(dialog, dialog->index);
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        case 1:
            if (Ov002_GetListSelectionLimit() > 1 || dialog->mode == -72) {
                dialog->selection = !dialog->selection;
                if (dialog->selection == 1) {
                    if (Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index) > 0) {
                        dialog->selection = 2;
                    }
                }
                Sound_PlayEffect(0x38, -1, 0, 3);
            }
            break;
        default:
            if (--dialog->cursor < 2) {
                dialog->cursor = 9;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        }
    } else if (gKeys.repeat & 0x10) {
        switch (dialog->cursor) {
        case 0: {
            int count = Ov002_GetCardListCount();
            if (++dialog->index >= count) {
                dialog->index = 0;
            }
        }
            Ov002_DrawDialogChoice(dialog, dialog->index);
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        case 1:
            if (Ov002_GetListSelectionLimit() > 1 || dialog->mode == -72) {
                dialog->selection = !dialog->selection;
                if (dialog->selection == 1) {
                    if (Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index) > 0) {
                        dialog->selection = 2;
                    }
                }
                Sound_PlayEffect(0x38, -1, 0, 3);
            }
            break;
        default:
            if (++dialog->cursor > 9) {
                dialog->cursor = 2;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        }
    } else if (gKeys.repeat & 0x40) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 2;
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        case 1:
            dialog->cursor = 0;
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        }
    } else if (gKeys.repeat & 0x80) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 1;
            if (Ov002_GetListSelectionLimit() > 1 || dialog->mode == -72) {
                dialog->selection = (Ov002_GetDisplayedListSelectionOrder(dialog,
                        dialog->index) > 0) + 1;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        case 1:
            break;
        default:
            dialog->cursor = 0;
            Sound_PlayEffect(0x38, -1, 0, 3);
            break;
        }
    }
}
