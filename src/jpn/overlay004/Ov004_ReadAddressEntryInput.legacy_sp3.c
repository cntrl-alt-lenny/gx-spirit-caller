#include "ov004_wifi.h"

void Ov004_ReadAddressEntryInput(void) {
    int key = Ov004_GetNumberPadResult();
    u8 *digits;
    int offset;

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (gOv004_AddressEntry->position == 0 && gOv004_AddressEntry->digits[2] == 0) {
            break;
        }
        Ov004_PlaySound(UI_SOUND_DELETE);
        if (gOv004_AddressEntry->digits[gOv004_AddressEntry->position * 3 + 2] == 0) {
            gOv004_AddressEntry->position--;
        }
        MI_CpuFill8(&gOv004_AddressEntry->digits[gOv004_AddressEntry->position * 3], 0, 3);
        if (gOv004_AddressEntry->position == 0 && gOv004_AddressEntry->digits[2] == 0) {
            Ov004_EnableNumberPadDelete(0);
        }
        Ov004_EnableNumberPadDigits(1);
        Ov004_EnableNumberPadNext(0);
        break;
    case 0x11:
        if (gOv004_AddressEntry->position < 3U &&
            gOv004_AddressEntry->digits[gOv004_AddressEntry->position * 3 + 2] != 0) {
            Ov004_PlaySound(UI_SOUND_TYPE);
            gOv004_AddressEntry->position++;
            Ov004_EnableNumberPadNext(0);
        }
        break;
    case 0x12:
        gOv004_AddressEntry->outcome = 0;
        Ov004_PlaySound(UI_SOUND_BACK);
        Ov004_SetScreen(Ov004_CloseAddressEntry);
        return;
    case 0x13:
        if (Ov004_IsAddressEntryValid() != 0) {
            Ov004_PlaySound(UI_SOUND_DECIDE);
            gOv004_AddressEntry->outcome = 1;
        } else {
            gOv004_AddressEntry->outcome = 2;
            Ov004_PlaySound(UI_SOUND_REFUSED);
        }
        gOv004_AddressEntry->position = 3;
        gOv004_AddressEntry->cursor->attr01 =
            (gOv004_AddressEntry->cursor->attr01 & 0xc1fffcff) | 0x200;
        Ov004_PlaceAddressEntryCursor();
        Ov004_TrimAddressEntryZeros();
        Ov004_SetScreen(Ov004_CloseAddressEntry);
        return;
    default:
        if (gOv004_AddressEntry->position == 3 && Ov004_IsAddressGroupFullOrAtLeast(26) != 0) {
            break;
        }
        Ov004_PlaySound(UI_SOUND_TYPE);
        digits = gOv004_AddressEntry->digits;
        offset = gOv004_AddressEntry->position * 3;
        if (digits[offset + 2] == 0) {
            digits[offset + 2] = key;
        } else if (digits[offset + 1] == 0) {
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (Ov004_IsAddressGroupFullOrAtLeast(26) != 0 && gOv004_AddressEntry->position < 3U) {
                gOv004_AddressEntry->position++;
            }
        } else {
            digits[offset] = digits[offset + 1];
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (gOv004_AddressEntry->position < 3U) {
                gOv004_AddressEntry->position++;
            }
        }
        Ov004_EnableNumberPadDelete(1);
        if (gOv004_AddressEntry->position < 3U) {
            Ov004_EnableNumberPadNext(1);
        } else {
            Ov004_EnableNumberPadNext(0);
        }
        if (gOv004_AddressEntry->position == 3 && Ov004_IsAddressGroupFullOrAtLeast(26) != 0) {
            Ov004_EnableNumberPadDigits(0);
        }
        break;
    }
    Ov004_DrawAddressEntry();
    Ov004_PlaceAddressEntryCursor();
}
