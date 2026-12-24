#include "ov004_wifi.h"

typedef void (*DigitReader)(u8 *digits);

/* Reads the current value of each purpose. */
typedef struct {
    DigitReader read[DIGITS_PURPOSES];
} DigitReaders;

typedef struct {
    u8 number[DIGITS_PURPOSES];
} DigitMessages;

extern const DigitReaders gOv004_AddressEntryGetters;
extern const DigitMessages gOv004_AddressEntryMessages;
extern const u8 gOv004_EmptyAddressGroup[];          /* "  0" */

/* Sets up the screen on which an address is typed. */
void Ov004_OpenAddressEntry(void) {
    DigitReaders readers = gOv004_AddressEntryGetters;
    DigitMessages messages = gOv004_AddressEntryMessages;
    int purpose;

    gOv004_AddressEntry = Ov004_AllocCleared(sizeof(DigitScreen), 4);
    Ov004_GetScreenArgs(&purpose, 0);
    readers.read[purpose](gOv004_AddressEntry->digits);
    if (memcmp(gOv004_AddressEntry->digits, gOv004_EmptyAddressGroup, 3) != 0) {
        gOv004_AddressEntry->position = 3;
    } else {
        MI_CpuFill8(gOv004_AddressEntry->digits, 0, DIGITS_COUNT);
        gOv004_AddressEntry->position = 0;
    }
    Ov004_LoadAddressEntry();
    Ov004_ShowTitle(purpose + 11);
    Ov004_OpenTopMessage(messages.number[purpose], -1, 0);
    Ov004_EnterStep(UI_STEP_3);
    gOv004_AddressEntry->canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    gOv004_AddressEntry->cursor = Ov004_CreateCellEntry(UI_BOTTOM, 0x3f);
    gOv004_AddressEntry->cursor->attr2 =
        gOv004_AddressEntry->cursor->attr2 & ~UI_OAM_PRIORITY_MASK | 3 << UI_OAM_PRIORITY_SHIFT;
    Ov004_PlaceAddressEntryCursor();
    Ov004_DrawAddressEntry();
    Ov004_SetScreen(Ov004_FadeInAddressEntry);
}
