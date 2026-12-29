/* Overlay 4 setup state. */
#ifndef GAME_OV004_SETUP_STATE_H_
#define GAME_OV004_SETUP_STATE_H_

#include "game/types.h"
#include "wifi_data.h"

/* Where the message under construction gets its items. */
extern u8 gOv004_WarpMessageItems[];
extern u8 gOv004_MoveQuestionBroken;
extern u8 gOv004_MoveQuestionAnswer;
extern u8 gOv004_AossFound;
extern u8 gOv004_AccessPointSearchResult;
extern u16 gOv004_AccessPointSearchFrames;
extern u8 gOv004_TestSucceeded;
extern u8 gOv004_WarpStep1Result;
extern u8 gOv004_WarpStep2Result;
extern u8 gOv004_WarpStep3Result;
extern struct UiTask *gOv004_AossSearchTask;
extern u8 gOv004_MoveWaitResult;
extern u8 gOv004_AossDoneFrames;
extern u8 gOv004_MoveRefusedFrames;
extern u8 gOv004_TestDoneFrames;
extern u8 gOv004_UsbDoneFrames;
extern u8 gOv004_WarpDoneFrames;
extern u8 gOv004_MoveFailedNewTopMessage;
extern u8 gOv004_EraseQuestionAnswer;
extern u8 gOv004_MoveFailedAnswer;
extern u8 gOv004_MoveWarningAnswer;
extern u8 gOv004_UsbGrantResult;
extern u8 gOv004_UsbInsertAnswer;
extern u16 gOv004_AossFinishFrames;
extern char gOv004_LanguagePath[];
extern u16 *gOv004_MbBitmaps[];
extern u8 gOv004_AccessPointCursor;
extern u8 gOv004_MoveSendingResult;
extern u8 gOv004_AossWepKeyBytes[];
extern u8 gOv004_SlotSettingsOrigin;
extern u8 gOv004_OptionsMenuChoice;
extern void *gOv004_OptionsMenuLitPalettes;
extern signed char gOv004_SlotMenuItem;
extern void *gOv004_SlotMenuLitPalettes;
extern u8 gOv004_TopMenuChoice;
extern void *gOv004_TopMenuLitPalettes;
extern u8 gOv004_OptionsMenuChosen;
/* frames each key has been held */
extern u8 gOv004_KeyFrames[14];
extern u8 gOv004_StylusFrames;
extern int gOv004_TestError;
extern s8 gOv004_SlotMenuLastItem;
extern u8 gOv004_SlotMenuChosen;
extern u8 gOv004_ScreensOff;

#endif
