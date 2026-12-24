#include "ov004_wifi.h"

#define SCROLL_TASK_PRIORITY 0x78

/* Moves the cursor of the settings list. */
void Ov004_MoveSlotSettingsCursor(int direction) {
    WifiProfile *profile = Ov004_GetProfile();
    int moved = 0;
    u8 item = gOv004_SlotSettingsItem;

    if (item == SLOT_ITEM_AUTO_DNS + 1 && !profile->autoAddress) {
        if (direction == UI_LEFT) {
            return;
        }
        if (direction == UI_RIGHT) {
            return;
        }
    }
    switch (item) {
    case 0:
        if (direction == UI_UP) {
            gOv004_SlotSettingsItem = SLOT_ITEM_TOP_BUTTON;
        } else if (direction == UI_DOWN) {
            gOv004_SlotSettingsRow++;
        } else {
            moved = 2;
        }
        break;
    case SLOT_ITEM_LAST:
        if (direction == UI_UP) {
            gOv004_SlotSettingsRow--;
        } else if (direction == UI_DOWN) {
            gOv004_SlotSettingsItem = gOv004_SlotSettings->lastButton;
        } else {
            moved = 2;
        }
        break;
    case SLOT_ITEM_TOP_BUTTON:
        if (direction == UI_UP) {
            if (gOv004_SlotSettings->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_SlotSettings->refused = 1;
            return;
        }
        if (direction == UI_DOWN) {
            gOv004_SlotSettingsItem = 0;
            gOv004_SlotSettingsRow = 0;
            gOv004_SlotSettingsScroll = 0;
            Ov004_DrawSlotSettings();
            Ov004_SetScrollPosition(0);
        } else {
            moved = 2;
        }
        break;
    case SLOT_ITEM_LEFT_BUTTON:
    case SLOT_ITEM_RIGHT_BUTTON:
        gOv004_SlotSettings->lastButton = item;
        if (direction == UI_UP) {
            gOv004_SlotSettingsItem = SLOT_ITEM_LAST;
            gOv004_SlotSettingsRow = SLOT_ROWS - 1;
            gOv004_SlotSettingsScroll = SLOT_SCROLL_END;
            Ov004_DrawSlotSettings();
            Ov004_SetScrollPosition(0x37);
        } else if (direction == UI_DOWN) {
            if (gOv004_SlotSettings->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_SlotSettings->refused = 1;
            return;
        } else if (item == SLOT_ITEM_LEFT_BUTTON) {
            gOv004_SlotSettingsItem = SLOT_ITEM_RIGHT_BUTTON;
        } else {
            gOv004_SlotSettingsItem = SLOT_ITEM_LEFT_BUTTON;
        }
        break;
    default:
        if (direction == UI_UP) {
            if (gOv004_SlotSettingsRow != 0) {
                gOv004_SlotSettingsRow--;
            } else {
                Ov004_PlaySound(UI_SOUND_SCROLL);
                gOv004_SlotSettings->scrollTask = Ov004_AddTask(UI_TASKS_FRAME,
                                                                Ov004_SlideSlotSettingsUp, 0,
                                                                SCROLL_TASK_PRIORITY);
                return;
            }
        } else if (direction == UI_DOWN) {
            if (gOv004_SlotSettingsRow < SLOT_ROWS - 1) {
                gOv004_SlotSettingsRow++;
            } else {
                Ov004_PlaySound(UI_SOUND_SCROLL);
                gOv004_SlotSettings->scrollTask = Ov004_AddTask(UI_TASKS_FRAME,
                                                                Ov004_SlideSlotSettingsDown, 0,
                                                                SCROLL_TASK_PRIORITY);
                return;
            }
        } else {
            moved = 2;
            if (item == SLOT_ITEM_AUTO_ADDRESS) {
                gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_ADDRESS + 1;
            } else if (item == SLOT_ITEM_AUTO_ADDRESS + 1) {
                gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_ADDRESS;
            } else if (item == SLOT_ITEM_AUTO_DNS) {
                gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_DNS + 1;
            } else if (item == SLOT_ITEM_AUTO_DNS + 1) {
                gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_DNS;
            } else {
                break;
            }
            Ov004_PlaySound(UI_SOUND_CURSOR);
            Ov004_ShowSlotSettingsCursor();
        }
        break;
    }
    if (moved == 2) {
        return;
    }
    Ov004_PlaySound(UI_SOUND_CURSOR);
    if (moved == 0) {
        Ov004_UpdateSlotSettingsItem();
    }
}
