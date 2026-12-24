#include "ov004_wifi.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Handles the buttons on the settings list. */
void Ov004_ReadSlotSettingsInput(void) {
    if (gOv004_SlotSettings->scrollTask) {
        return;
    }
    if (gOv004_SlotSettings->dragging) {
        return;
    }
    if (Ov004_ReadSlotSettingsStylus()) {
        return;
    }
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_ChooseSlotSettingsItem(gOv004_SlotSettingsItem);
        return;
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_PlaySound(UI_SOUND_BACK);
        gOv004_SlotSettings->outcome = 13;
        Ov004_SetScreen(Ov004_CloseSlotSettings);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_L)) {
        if (gOv004_SlotSettingsScroll == SLOT_SCROLL_END) {
            if (gOv004_SlotSettings->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_SlotSettings->refused = 1;
            return;
        }
        Ov004_PlaySound(UI_SOUND_SCROLL);
        gOv004_SlotSettings->scrollTask = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsDown,
                                                        0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_L)) {
        gOv004_SlotSettings->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_R)) {
        if (gOv004_SlotSettingsScroll == 0) {
            if (gOv004_SlotSettings->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_SlotSettings->refused = 1;
            return;
        }
        Ov004_PlaySound(UI_SOUND_SCROLL);
        gOv004_SlotSettings->scrollTask = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsUp,
                                                        0, SCROLL_TASK_PRIORITY);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_R)) {
        gOv004_SlotSettings->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveSlotSettingsCursor(UI_UP);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_UP)) {
        gOv004_SlotSettings->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveSlotSettingsCursor(UI_DOWN);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_DOWN)) {
        gOv004_SlotSettings->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveSlotSettingsCursor(UI_LEFT);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveSlotSettingsCursor(UI_RIGHT);
    }
}
