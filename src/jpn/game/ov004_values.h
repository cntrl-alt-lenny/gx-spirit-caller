/* Overlay 4 values. */
#ifndef GAME_OV004_VALUES_H_
#define GAME_OV004_VALUES_H_

#include "game/types.h"

extern unsigned short gOv004_KeyCharactersPlain[50];
extern unsigned short gOv004_KeyCharactersShift[50];
extern unsigned short gOv004_KeyCharactersCaps[50];
extern unsigned char gOv004_KeyCodesPlain[48];
extern unsigned char gOv004_KeyCodesShift[48];
extern unsigned char gOv004_KeyCodesCaps[48];
/* from 0x80 on */
extern const u16 gOv004_Cp1252Letters[32];
/* cells of the signal bars */
extern const u8 gOv004_SignalLevelCells[4];
extern const u8 gOv004_ConnectionStatusCells[4];
extern const u8 gOv004_AddressEntryColumns[12];
extern const u16 gOv004_SlotSettingsMapOffsets[10];
extern unsigned short gOv004_SlotSettingsAddressFormat[16];
extern const u8 gOv004_TextEntryColumns[16];
typedef struct { u16 width, height; } TextEntryCellSize;
extern const TextEntryCellSize gOv004_TextEntryCellSize;
extern const u8 gOv004_FunctionKeyCodes[8];
extern const unsigned char *gOv004_KeyboardCodes[3];
extern u32 gOv004_AossCrcTable[0x100];
extern int gOv004_FunctionKeySounds[4];
extern const u8 gOv004_NoAddress[4];
/* "  0" */
extern unsigned char gOv004_EmptyAddressGroup[4];
/* from TEXT_LIST: what the states of a row say */
extern const int gOv004_FriendsTexts[4];
/* cells of the function keys */
extern const u8 gOv004_FunctionKeyCells[4];
/* characters on the keys */
extern const unsigned short *gOv004_KeyboardCharacters[3];
extern const u8 gOv004_SlotSettingsFrameCells[][3];
/* the block's type for each sort */
extern u8 gOv004_AossBlockTypes[4];
/* the current step */
extern int gOv004_AossStep;
extern const u8 gOv004_SetupDialogButtonSlots[][2];
extern const u8 gOv004_RowCursorCells[][2];
/* L"%02X-%02X-%02X-%02X-%02X-%02X" */
extern unsigned short gOv004_MacAddressFormat[30];
/* L"%04d-%04d-%04d-%04d" */
extern unsigned short gOv004_WifiIdFormat[20];
/* L"-------------------" */
extern unsigned short gOv004_NoWifiId[20];
extern unsigned short gOv004_TestErrorFormat[4];
extern const unsigned char gOv004_AossUserName[12];

#endif
