#ifndef OV004_SETUP_TABLES_H
#define OV004_SETUP_TABLES_H

#include "ov004_setup_digits.h"

/* The screen routines copy each record without the padding between records. */
typedef struct { u8 count[5]; } UiRowCounts;
typedef struct { UiRowCounts rows; u8 pad05[3]; } UiRowTable;

extern const UiRowTable gOv004_KeyboardRowButtons;
extern const UiRowTable gOv004_KeyboardRowKeys;
extern const UiRowTable gOv004_KeyboardRowFunctionKeys;
extern const UiRowTable gOv004_NumberPadRowButtons;
extern const UiRowTable gOv004_NumberPadRowDigits;
extern const UiRowTable gOv004_NumberPadRowSmallKeys;

typedef struct {
    UiPoint position;
    UiPoint size;
} UiLabelArea;

extern const UiLabelArea gOv004_NumberPadLabelArea;
extern const UiLabelArea gOv004_AddressEntryCellArea;
extern const UiArea gOv004_TestErrorTextArea;

typedef struct { u8 value; } UiPaletteIndex;
typedef struct { u8 v[2]; } UiPalettePair;
typedef struct { u8 v[4]; } UiPaletteTable;
typedef struct { u8 key[4]; } UiChoiceItems;
typedef struct { u8 index[14]; } UiCursorIndices;
typedef struct { UiPaletteIndex palette; u8 pad01[3]; } UiPaletteSlot;
typedef struct { UiPalettePair palettes; u8 pad02[2]; } UiPalettePairSlot;
typedef struct { UiCursorIndices items; u8 pad0e[2]; } UiCursorTable;

extern const UiPalettePairSlot gOv004_TopMenuPalettes;
extern const UiPaletteSlot gOv004_SearchAgainPalette;
extern const u8 gOv004_SlotSettingsButtonPalettes[4];
extern const UiChoiceItems gOv004_SlotSettingsChoiceItems;
extern const UiCursorTable gOv004_SlotSettingsItemCursors;
extern const UiPaletteTable gOv004_ConnectionMenuPalettes;
extern const UiPaletteTable gOv004_ConnectionStatusPalettes;
extern const UiPaletteTable gOv004_SlotMenuPalettes;

/* The paths include their terminating zero. */
typedef struct { char name[21]; } UiPath21;
typedef struct { char name[22]; } UiPath22;
typedef struct { char name[23]; } UiPath23;
typedef struct { char name[25]; } UiPath25;
typedef struct { UiPath21 path; u8 pad15[3]; } UiPathSlot21;
typedef struct { UiPath22 path; u8 pad16[2]; } UiPathSlot22;
typedef struct { UiPath23 path; u8 pad17; } UiPathSlot23;
typedef struct { UiPath25 path; u8 pad19[3]; } UiPathSlot25;

extern const UiPathSlot22 gOv004_PathYbBgStep11Ncl;
extern const UiPathSlot22 gOv004_PathYbBgOptionNcl;
extern const UiPathSlot23 gOv004_PathYbBgOption1Ncl;
extern const UiPathSlot22 gOv004_PathYbBgStep31Ncl;
extern const UiPathSlot25 gOv004_PathXb4ApListBackNsc;
extern const UiPathSlot21 gOv004_PathYbBgStep2Ncl;
extern const UiPathSlot22 gOv004_PathYbBgStep21Ncl;
extern const UiPathSlot23 gOv004_PathJb3ListBackNsc;
extern const UiPathSlot22 gOv004_PathYbBgStep11Ncl2;
extern const UiPathSlot22 gOv004_PathYbBgStep21Ncl2;

typedef struct { int ids[2]; } UiTextQuestions;
typedef struct { int id[3]; } UiSavedMessages;
typedef struct { u8 digits[4]; } UiDigitGroup;
typedef struct { u8 number[DIGITS_PURPOSES]; } UiAddressMessages;
typedef struct { UiAddressMessages messages; u8 pad05[3]; } UiAddressMessageTable;

typedef struct { void (*fn[2])(const void *text); } UiTextSetters;
typedef struct { void (*fn[DIGITS_PURPOSES])(const u8 *digits); } UiAddressSetters;
typedef struct { void (*read[DIGITS_PURPOSES])(char *digits); } UiAddressGetters;

extern const UiTextQuestions gOv004_TextEntryQuestions;
extern const UiTextSetters gOv004_TextEntrySetters;
extern const UiDigitGroup gOv004_AddressGroupMaximum;
extern const UiAddressMessageTable gOv004_AddressEntryMessages;
extern const UiAddressGetters gOv004_AddressEntryGetters;
extern const UiAddressSetters gOv004_AddressEntrySetters;
extern const UiSavedMessages gOv004_SettingsSavedMessages;

/* Ov004_WaitForChangesSavedFade opens the sixth layout. */
#define DIALOG_LAYOUTS 6
typedef struct { u8 dimmed[DIALOG_LAYOUTS]; } UiDialogDims;
typedef struct { UiDialogDims layouts; u8 pad06[2]; } UiDialogDimTable;

extern const UiDialogDimTable gOv004_SetupDialogDimsSecondWindow;
extern const u8 gOv004_SetupDialogCells[8];

#endif
