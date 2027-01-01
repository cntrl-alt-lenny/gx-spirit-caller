/* The functions of the Wi-Fi settings program that are called from a file other than their own.
 * Those that the ov004_setup headers describe are declared there. */
#ifndef OV004_WIFI_FUNCTIONS_H
#define OV004_WIFI_FUNCTIONS_H

#include "game/ov004_profile.h"

/* ---- Wait icon ---- */

extern void Ov004_UpdateWaitIcon(UiTask *task, void *arg);
extern void Ov004_HideWaitIcon(void);
extern void Ov004_ShowWaitIcon(int palette);

/* ---- Button bar ---- */

extern void Ov004_ReleaseBarButton(UiTask *task, void *arg);
extern void Ov004_FreeButtonBar(UiTask *task, void *arg);
extern void Ov004_SlideBarOut(UiTask *task, void *arg);
extern void Ov004_ReadBarButtons(UiTask *task, void *arg);
extern void Ov004_DelayBarButtons(UiTask *task, void *arg);
extern void Ov004_SlideBarIn(UiTask *task, void *arg);
extern void Ov004_PlaceButtonBar(int top);
extern void Ov004_LockButtonBar(void);
extern void Ov004_UnlockButtonBar(void);
extern int Ov004_IsButtonBarNotClosing(void);
extern void Ov004_SetBarResult(s8 result);
extern void Ov004_AnswerButtonBar(s8 result);
extern int Ov004_GetBarResult(void);
extern void Ov004_CloseButtonBar(void);
extern void Ov004_OpenButtonBar(int layout);

/* ---- Upper screen, message window, titles, cursor ---- */

extern int Ov004_CloseTopMessage(void);
extern void Ov004_ResetTopMessage(void);
extern int Ov004_GetTextFlags(void);
extern void Ov004_ShowMessageWithName(u16 *name, int message);
extern void Ov004_ShowMessage(int message);
extern void Ov004_EnterButtonBar(int layout);
extern void Ov004_EnterStep(int step);
extern void Ov004_LoadGraphics(const char *path, UiLoadFunc load);
extern char *Ov004_GetLanguagePath(const char *path);
extern void Ov004_HideCursor(void);
extern void Ov004_ShowCursor(int left, int right, int top, int bottom);
extern void Ov004_ShowRowCursor(int height, int left, int right, int y);
extern void Ov004_FreeCursor(void);
extern void Ov004_InitCursor(void);
extern void Ov004_SendTitle(UiTask *task, void *arg);
extern void Ov004_ShowSlotTitle(void);
extern void Ov004_ShowSlotSettingsTitle(void);
extern void Ov004_ShowTitle(int title);
extern void Ov004_FreeTitle(void);
extern void Ov004_InitTitle(void);

/* ---- Signal icon ---- */

extern void Ov004_UpdateSignalIcon(UiTask *task, void *arg);
extern void Ov004_HideSignalIcon(void);
extern void Ov004_ShowSignalIcon(int type);

/* ---- Keyboard ---- */

extern void Ov004_FreeKeyboard(UiTask *task, void *arg);
extern void Ov004_SlideOutKeyRow1(UiTask *task, void *arg);
extern void Ov004_SlideOutKeyRow2(UiTask *task, void *arg);
extern void Ov004_SlideOutKeyRow3(UiTask *task, void *arg);
extern void Ov004_SlideOutKeyRow4(UiTask *task, void *arg);
extern void Ov004_SlideOutKeyboardButtons(UiTask *task, void *arg);
extern void Ov004_ShowKeyboardCursor(void);
extern void Ov004_SetKeyLit(int index, int state);
extern void Ov004_PlaceKeyboardRow(int page, int row, int y);
extern void Ov004_ReadKeyboardButtons(void);
extern void Ov004_HandleKeyHeld(void);
extern void Ov004_HandleKeyReleased(void);
extern void Ov004_HandleKeyTouched(void);
extern void Ov004_UpdateKeyboard(UiTask *task, void *arg);
extern void Ov004_SlideInKeyboardButtons(struct UiTask *task, void *arg);
extern void Ov004_SlideInKeyRow4(UiTask *task, void *arg);
extern void Ov004_SlideInKeyRow3(UiTask *task, void *arg);
extern void Ov004_SlideInKeyRow2(UiTask *task, void *arg);
extern void Ov004_SlideInKeyRow1(UiTask *task, void *arg);
extern int Ov004_IsKeyboardOpen(void);
extern void Ov004_EnableTyping(u8 value);
extern void Ov004_EnableDelete(u8 value);
extern int Ov004_GetTypedKey(void);
extern void Ov004_CloseKeyboard(void);
extern void Ov004_OpenKeyboard(void);

/* ---- Number pad ---- */

extern void Ov004_FreeNumberPad(UiTask *task, void *arg);
extern void Ov004_SlideOutDigitRow1(UiTask *task, void *arg);
extern void Ov004_SlideOutDigitRow2(UiTask *task, void *arg);
extern void Ov004_SlideOutDigitRow3(UiTask *task, void *arg);
extern void Ov004_SlideOutDigitRow4(UiTask *task, void *arg);
extern void Ov004_SlideOutNumberPadButtons(UiTask *task, void *arg);
extern void Ov004_MoveNumberPadCursor(int direction);
extern void Ov004_ShowNumberPadCursor(void);
extern void Ov004_SetNumberPadKeyLit(int index, int state);
extern void Ov004_PlaceNumberPadRow(int row, int y);
extern void Ov004_ReadNumberPadButtons(void);
extern void Ov004_LightNumberPadKey(int index);
extern void Ov004_HandleNumberPadHeld(void);
extern void Ov004_HandleNumberPadReleased(void);
extern void Ov004_HandleNumberPadTouched(void);
extern void Ov004_UpdateNumberPad(UiTask *task, void *arg);
extern void Ov004_SlideInNumberPadButtons(UiTask *task, void *arg);
extern void Ov004_SlideInDigitRow4(struct UiTask *task, void *arg);
extern void Ov004_SlideInDigitRow3(UiTask *task, void *arg);
extern void Ov004_SlideInDigitRow2(struct UiTask *task, void *arg);
extern void Ov004_SlideInDigitRow1(UiTask *task, void *arg);
extern int Ov004_IsNumberPadOpen(void);
extern void Ov004_EnableNumberPadNext(u8 value);
extern void Ov004_EnableNumberPadDigits(u8 value);
extern void Ov004_EnableNumberPadDelete(u8 value);
extern u8 Ov004_GetNumberPadResult(void);
extern void Ov004_CloseNumberPad(void);
extern void Ov004_OpenNumberPad(void);

/* ---- Calls of the AOSS client ---- */

extern void Ov004_FreeAossMemory(void *block);
extern void *Ov004_AllocAossMemory(u32 size);
extern int Ov004_RunAoss(void);
extern void Ov004_EndAoss(int save);
extern void Ov004_StartAoss(void);

/* ---- Start, end, main loop ---- */

extern void Ov004_EndProgram(void);
extern int Ov004_HasOption(u32 options);
extern u32 Ov004_GetStartMode(void);
extern int Ov004_GetLanguage(void);
extern void Ov004_GetScreenEntry(int *steps, int *bar);
extern void Ov004_FreeSystem(void);
extern void Ov004_InitDisplays(void);
extern void Ov004_InitSystem(void);
extern BOOL Ov004_SetOptions(int language, u32 options);

/* ---- Messages ---- */

extern u16 *Ov004_GetMessageWithDigit(MessageFile *file, int message, int index, int digit);
extern u16 *Ov004_GetMessage(MessageFile *file, u32 message);
extern void Ov004_FreeMessages(MessageFile *file);
extern MessageFile *Ov004_LoadMessages(const char *path);
extern void Ov004_FreeMessageFiles(void);
extern void Ov004_InitMessageFiles(void);

/* ---- Moving the settings: the screens' side ---- */

extern void Ov004_UpdateSettingsMove(UiTask *task, void *arg);
extern PlayerLabel *Ov004_GetMoveConsole(void);
extern int Ov004_AcceptMove(void);
extern void Ov004_SetMoveCallback(void (*callback)(int event));
extern int Ov004_IsMoveEnded(void);
extern void Ov004_CloseMove(UiTask *task, void *arg);
extern void Ov004_EndSettingsMove(void);
extern void Ov004_StartSettingsMove(void (*callback)(int event));

/* ---- Calls of the WARPSTAR client ---- */

extern void Ov004_FreeWarpMemory(void *block);
extern void *Ov004_AllocWarpMemory(int size);
extern void Ov004_SetWarpStatus(WarpStatus *status);
extern void Ov004_SaveWarpSettings(void);
extern int Ov004_GetWarpState(void);
extern void Ov004_EndWarp(void);
extern void Ov004_StartWarp(void);

/* ---- Screens ---- */

extern void Ov004_LeaveProgram(void);
extern void Ov004_FadeOutProgram(void);
extern void Ov004_OpenFirstScreen(void);
extern void Ov004_FadeInProgram(void);
extern void Ov004_LoadProgram(void);
extern void Ov004_LightTopMenuChoice(void);
extern void Ov004_MoveTopMenuCursor(int mode);
extern void Ov004_LeaveTopMenu(void);
extern void Ov004_FadeOutTopMenu(void);
extern void Ov004_CloseTopMenu(void);
extern void Ov004_HandleTopMenuAnswer(void);
extern void Ov004_UpdateTopMenu(void);
extern void Ov004_ReadTopMenuInput(void);
extern void Ov004_RunTopMenu(void);
extern void Ov004_WaitForTopMenuBar(void);
extern void Ov004_WaitForTopMenuFade(void);
extern void Ov004_FadeInTopMenu(void);
extern void Ov004_LoadTopMenu(void);
extern void Ov004_OpenTopMenu(void);
extern void Ov004_WaitForEraseDialogClosed(void);
extern void Ov004_HandleEraseDialogAnswer(void);
extern void Ov004_LeaveEraseQuestion(void);
extern void Ov004_FadeOutEraseQuestion(void);
extern void Ov004_CloseEraseQuestion(void);
extern void Ov004_HandleEraseQuestionAnswer(void);
extern void Ov004_UpdateEraseQuestion(void);
extern void Ov004_ReadEraseQuestionInput(void);
extern void Ov004_RunEraseQuestion(void);
extern void Ov004_WaitForEraseQuestionBar(void);
extern void Ov004_WaitForEraseQuestionFade(void);
extern void Ov004_FadeInEraseQuestion(void);
extern void Ov004_LoadEraseQuestion(void);
extern void Ov004_OpenEraseQuestion(void);
extern void Ov004_PowerOffAfterErase(void);
extern void Ov004_FadeOutEraseDone(void);
extern void Ov004_CloseEraseDone(void);
extern void Ov004_HandleEraseDoneAnswer(void);
extern void Ov004_UpdateEraseDone(void);
extern void Ov004_ReadEraseDoneInput(void);
extern void Ov004_RunEraseDone(void);
extern void Ov004_WaitForEraseDoneBar(void);
extern void Ov004_WaitForEraseDoneFade(void);
extern void Ov004_FadeInEraseDone(void);
extern void Ov004_LoadEraseDone(void);
extern void Ov004_OpenEraseDone(void);
extern void Ov004_LeaveSystemInfo(void);
extern void Ov004_FadeOutSystemInfo(void);
extern void Ov004_CloseSystemInfo(void);
extern void Ov004_HandleSystemInfoAnswer(void);
extern void Ov004_UpdateSystemInfo(void);
extern void Ov004_ReadSystemInfoInput(void);
extern void Ov004_RunSystemInfo(void);
extern void Ov004_WaitForSystemInfoBar(void);
extern void Ov004_WaitForSystemInfoFade(void);
extern void Ov004_FadeInSystemInfo(void);
extern void Ov004_ShowSystemInfo(void);
extern void Ov004_LoadSystemInfo(void);
extern void Ov004_OpenSystemInfo(void);
extern void Ov004_LightOptionsMenuChoice(void);
extern void Ov004_MoveOptionsMenuCursor(int dir);
extern void Ov004_LeaveOptionsMenu(void);
extern void Ov004_FadeOutOptionsMenu(void);
extern void Ov004_CloseOptionsMenu(void);
extern void Ov004_HandleOptionsMenuAnswer(void);
extern void Ov004_UpdateOptionsMenu(void);
extern void Ov004_ReadOptionsMenuInput(void);
extern void Ov004_RunOptionsMenu(void);
extern void Ov004_WaitForOptionsMenuBar(void);
extern void Ov004_WaitForOptionsMenuFade(void);
extern void Ov004_FadeInOptionsMenu(void);
extern void Ov004_LoadOptionsMenu(void);
extern void Ov004_OpenOptionsMenu(void);
extern void Ov004_HandleMoveSendingEvent(int mode);
extern void Ov004_LeaveMoveSending(void);
extern void Ov004_FadeOutMoveSending(void);
extern void Ov004_UpdateMoveSending(void);
extern void Ov004_ReadMoveSendingInput(void);
extern void Ov004_RunMoveSending(void);
extern void Ov004_WaitForMoveSendingFade(void);
extern void Ov004_FadeInMoveSending(void);
extern void Ov004_LoadMoveSending(void);
extern void Ov004_OpenMoveSending(void);
extern void Ov004_PowerOffAfterMove(void);
extern void Ov004_FadeOutMoveDone(void);
extern void Ov004_CloseMoveDone(void);
extern void Ov004_HandleMoveDoneAnswer(void);
extern void Ov004_UpdateMoveDone(void);
extern void Ov004_ReadMoveDoneInput(void);
extern void Ov004_RunMoveDone(void);
extern void Ov004_WaitForMoveDoneBar(void);
extern void Ov004_WaitForMoveDoneFade(void);
extern void Ov004_FadeInMoveDone(void);
extern void Ov004_SetMoveDoneLayerPriorities(void);
extern void Ov004_OpenMoveDone(void);
extern void Ov004_LeaveMoveAbout(void);
extern void Ov004_FadeOutMoveAbout(void);
extern void Ov004_CloseMoveAbout(void);
extern void Ov004_HandleMoveAboutAnswer(void);
extern void Ov004_UpdateMoveAbout(void);
extern void Ov004_ReadMoveAboutInput(void);
extern void Ov004_RunMoveAbout(void);
extern void Ov004_WaitForMoveAboutBar(void);
extern void Ov004_WaitForMoveAboutFade(void);
extern void Ov004_FadeInMoveAbout(void);
extern void Ov004_SetMoveAboutLayerPriorities(void);
extern void Ov004_OpenMoveAbout(void);
extern void Ov004_LeaveMoveWarning(void);
extern void Ov004_FadeOutMoveWarning(void);
extern void Ov004_CloseMoveWarning(void);
extern void Ov004_HandleMoveWarningAnswer(void);
extern void Ov004_UpdateMoveWarning(void);
extern void Ov004_ReadMoveWarningInput(void);
extern void Ov004_RunMoveWarning(void);
extern void Ov004_WaitForMoveWarningBar(void);
extern void Ov004_WaitForMoveWarningFade(void);
extern void Ov004_FadeInMoveWarning(void);
extern void Ov004_LoadMoveWarning(void);
extern void Ov004_OpenMoveWarning(void);
extern void Ov004_CountMoveRefusedFrames(void);
extern void Ov004_LeaveMoveRefused(void);
extern void Ov004_FadeOutMoveRefused(void);
extern void Ov004_UpdateMoveRefused(void);
extern void Ov004_RunMoveRefused(void);
extern void Ov004_WaitForMoveRefusedFade(void);
extern void Ov004_FadeInMoveRefused(void);
extern void Ov004_LoadMoveRefused(void);
extern void Ov004_OpenMoveRefused(void);
extern void Ov004_LeaveMoveFailed(void);
extern void Ov004_FadeOutMoveFailed(void);
extern void Ov004_CloseMoveFailed(void);
extern void Ov004_HandleMoveFailedAnswer(void);
extern void Ov004_UpdateMoveFailed(void);
extern void Ov004_ReadMoveFailedInput(void);
extern void Ov004_RunMoveFailed(void);
extern void Ov004_WaitForMoveFailedBar(void);
extern void Ov004_WaitForMoveFailedFade(void);
extern void Ov004_FadeInMoveFailed(void);
extern void Ov004_LoadMoveFailed(void);
extern void Ov004_OpenMoveFailed(void);
extern void Ov004_HandleMoveQuestionEvent(int event);
extern void Ov004_LeaveMoveQuestion(void);
extern void Ov004_AnswerMoveConsole(void);
extern void Ov004_FadeOutMoveQuestion(void);
extern void Ov004_UpdateMoveQuestion(void);
extern void Ov004_ReadMoveQuestionInput(void);
extern void Ov004_RunMoveQuestion(void);
extern void Ov004_WaitForMoveQuestionDialog(void);
extern void Ov004_WaitForMoveQuestionFade(void);
extern void Ov004_FadeInMoveQuestion(void);
extern void Ov004_LoadMoveQuestion(void);
extern void Ov004_OpenMoveQuestion(void);
extern void Ov004_HandleMoveWaitEvent(int which);
extern void Ov004_LeaveMoveWait(void);
extern void Ov004_FadeOutMoveWait(void);
extern void Ov004_CloseMoveWait(void);
extern void Ov004_HandleMoveWaitAnswer(void);
extern void Ov004_UpdateMoveWait(void);
extern void Ov004_ReadMoveWaitInput(void);
extern void Ov004_RunMoveWait(void);
extern void Ov004_WaitForMoveWaitBar(void);
extern void Ov004_WaitForMoveWaitFade(void);
extern void Ov004_FadeInMoveWait(void);
extern void Ov004_LoadMoveWait(void);
extern void Ov004_OpenMoveWait(void);
extern int Ov004_IsLidClosedInMoveWait(void);
extern void Ov004_CancelAossSearch(void);
extern void Ov004_FinishAossSearch(void);
extern void Ov004_WaitForAossDialogClosed(void);
extern void Ov004_HandleAossDialogAnswer(void);
extern void Ov004_RunAossSearchTask(UiTask *task, void *arg);
extern void Ov004_LeaveAossSearch(void);
extern void Ov004_FadeOutAossSearch(void);
extern void Ov004_CloseAossSearch(void);
extern void Ov004_HandleAossSearchAnswer(void);
extern void Ov004_UpdateAossSearch(void);
extern void Ov004_ReadAossSearchInput(void);
extern void Ov004_RunAossSearch(void);
extern void Ov004_WaitForAossSearchBar(void);
extern void Ov004_WaitForAossSearchFade(void);
extern void Ov004_FadeInAossSearch(void);
extern void Ov004_LoadAossSearch(void);
extern void Ov004_OpenAossSearch(void);
extern int Ov004_IsLidClosedInAossSearch(void);
extern void Ov004_CountAossDoneFrames(void);
extern void Ov004_LeaveAossDone(void);
extern void Ov004_FadeOutAossDone(void);
extern void Ov004_UpdateAossDone(void);
extern void Ov004_RunAossDone(void);
extern void Ov004_WaitForAossDoneFade(void);
extern void Ov004_FadeInAossDone(void);
extern void Ov004_LoadAossDone(void);
extern void Ov004_OpenAossDone(void);
extern void Ov004_WaitForAccessPointDialogClosed(void);
extern void Ov004_HandleAccessPointDialogAnswer(void);
extern void Ov004_LightSearchAgainButton(void);
extern void Ov004_ScrollAccessPointsDown(void);
extern void Ov004_ScrollAccessPointsUp(void);
extern void Ov004_MoveAccessPointCursor(int direction);
extern void Ov004_ShowAccessPointCursor(void);
extern void Ov004_SendAccessPointScroll(UiTask *task, void *arg);
extern void Ov004_SlideAccessPointsDown(UiTask *a, void *arg);
extern void Ov004_SlideAccessPointsUp(UiTask *task, void *arg);
extern void Ov004_PlaceAccessPointIcons(void);
extern void Ov004_SetAccessPointIcons(int index, int slot);
extern void Ov004_DrawAccessPointName(int index, int row);
extern void Ov004_DrawAccessPoints(void);
extern void Ov004_LeaveAccessPoints(void);
extern void Ov004_FadeOutAccessPoints(void);
extern void Ov004_CloseAccessPoints(void);
extern void Ov004_HandleAccessPointsAnswer(void);
extern void Ov004_HandleAccessPointScrollBar(void);
extern void Ov004_ReadAccessPointsInput(void);
extern void Ov004_RunAccessPoints(void);
extern void Ov004_WaitForAccessPointsBar(void);
extern void Ov004_WaitForAccessPointsFade(void);
extern void Ov004_FadeInAccessPoints(void);
extern void Ov004_CreateAccessPointIcons(void);
extern void Ov004_CreateAccessPointScrollBar(void);
extern void Ov004_LoadAccessPoints(void);
extern void Ov004_OpenAccessPoints(void);
extern void Ov004_WaitForInvalidTextDialogClosed(void);
extern void Ov004_HandleInvalidTextDialogAnswer(void);
extern void Ov004_FinishTextEntryQuestion(void);
extern void Ov004_HandleTextEntryQuestionAnswer(void);
extern void Ov004_PlaceTextEntryCursor(void);
extern void Ov004_DrawTextEntry(void);
extern void Ov004_LeaveTextEntry(void);
extern void Ov004_HandleTextEntryAnswer(void);
extern void Ov004_CloseTextEntryKeyboard(void);
extern void Ov004_CloseTextEntry(void);
extern void Ov004_UpdateTextEntry(void);
extern void Ov004_ReadTextEntryInput(void);
extern void Ov004_RunTextEntry(void);
extern void Ov004_WaitForTextEntryKeyboard(void);
extern void Ov004_WaitForTextEntryFade(void);
extern void Ov004_FadeInTextEntry(void);
extern void Ov004_LoadTextEntry(void);
extern void Ov004_OpenTextEntry(void);
extern void Ov004_WaitForInvalidAddressDialogClosed(void);
extern void Ov004_HandleInvalidAddressDialogAnswer(void);
extern int Ov004_IsAddressEntryValid(void);
extern void Ov004_TrimAddressEntryZeros(void);
extern void Ov004_FinishAddressEntryQuestion(void);
extern void Ov004_HandleAddressEntryQuestionAnswer(void);
extern void Ov004_PlaceAddressEntryCursor(void);
extern void Ov004_DrawAddressEntry(void);
extern void Ov004_LeaveAddressEntry(void);
extern void Ov004_HandleAddressEntryAnswer(void);
extern void Ov004_CloseAddressEntryNumberPad(void);
extern void Ov004_CloseAddressEntry(void);
extern void Ov004_UpdateAddressEntry(void);
extern int Ov004_IsAddressGroupFullOrAtLeast(int limit);
extern void Ov004_ReadAddressEntryInput(void);
extern void Ov004_RunAddressEntry(void);
extern void Ov004_WaitForAddressEntryNumberPad(void);
extern void Ov004_WaitForAddressEntryFade(void);
extern void Ov004_FadeInAddressEntry(void);
extern void Ov004_LoadAddressEntry(void);
extern void Ov004_OpenAddressEntry(void);
extern void Ov004_SetTestError(int error);
extern void Ov004_LeaveTestFailed(void);
extern void Ov004_FadeOutTestFailed(void);
extern void Ov004_CloseTestFailed(void);
extern void Ov004_HandleTestFailedAnswer(void);
extern void Ov004_UpdateTestFailed(void);
extern void Ov004_ReadTestFailedInput(void);
extern void Ov004_RunTestFailed(void);
extern void Ov004_WaitForTestFailedBar(void);
extern void Ov004_WaitForTestFailedFade(void);
extern void Ov004_FadeInTestFailed(void);
extern void Ov004_ShowTestError(void);
extern void Ov004_LoadTestFailed(void);
extern void Ov004_OpenTestFailed(void);
extern void Ov004_SetSlotSettingsOrigin(u8 value);
extern void Ov004_WaitForSlotSettingsDialogClosed(void);
extern void Ov004_HandleSlotSettingsDialogAnswer(void);
extern int Ov004_AreSlotSettingsValid(void);
extern void Ov004_LightSlotSettingsChoice(void);
extern void Ov004_UpdateSlotSettingsLights(UiTask *task, void *arg);
extern void Ov004_LightSlotSettingsButton(void);
extern void Ov004_SetSlotSettingsItem(int index);
extern void Ov004_UpdateSlotSettingsItem(void);
extern void Ov004_ShowSlotSettingsCursor(void);
extern void Ov004_SendSlotSettingsScroll(UiTask *task, void *arg);
extern int Ov004_GetSlotSettingsLine(int a);
extern int Ov004_GetSlotSettingsRow(int value);
extern int Ov004_GetTouchedSlotSettingsItem(void);
extern void Ov004_PlaceSlotSettingsSprites(void);
extern void Ov004_DrawSlotSettingsAddress(u8 *addr, int row);
extern void Ov004_DrawSlotSettingsName(const u8 *name, int row);
extern void Ov004_SetSlotSettingsFrame(int a, int b, int c);
extern int Ov004_IsSlotSettingsItemEnabled(int item);
extern void Ov004_DrawSlotSettingsFrames(int line, int row);
extern void Ov004_DrawSlotSettingsLine(int line, int row);
extern void Ov004_DrawSlotSettings(void);
extern void Ov004_LeaveSlotSettings(void);
extern void Ov004_FadeOutSlotSettings(void);
extern void Ov004_CloseSlotSettings(void);
extern void Ov004_HandleSlotSettingsScrollBar(void);
extern void Ov004_ChangeAutoDns(int value);
extern void Ov004_ChangeAutoAddress(int enabled);
extern void Ov004_ChooseSlotSettingsItem(int selection);
extern int Ov004_ReadSlotSettingsStylus(void);
extern void Ov004_ReadSlotSettingsInput(void);
extern void Ov004_RunSlotSettings(void);
extern void Ov004_WaitForSlotSettingsFade(void);
extern void Ov004_FadeInSlotSettings(void);
extern void Ov004_ResetSlotSettingsCursor(void);
extern void Ov004_LoadSlotSettings(void);
extern void Ov004_OpenSlotSettings(void);
extern void Ov004_LeaveChangesSaved(void);
extern void Ov004_FadeOutChangesSaved(void);
extern void Ov004_UpdateChangesSaved(void);
extern void Ov004_ReadChangesSavedInput(void);
extern void Ov004_RunChangesSaved(void);
extern void Ov004_WaitForChangesSavedFade(void);
extern void Ov004_FadeInChangesSaved(void);
extern void Ov004_LoadChangesSaved(void);
extern void Ov004_OpenChangesSaved(void);
extern void Ov004_WaitForWarpStep2DialogClosed(void);
extern void Ov004_HandleWarpStep2DialogAnswer(void);
extern void Ov004_CheckWarpStep2(void);
extern void Ov004_LeaveWarpStep2(void);
extern void Ov004_FadeOutWarpStep2(void);
extern void Ov004_CloseWarpStep2(void);
extern void Ov004_HandleWarpStep2Answer(void);
extern void Ov004_UpdateWarpStep2(void);
extern void Ov004_ReadWarpStep2Input(void);
extern void Ov004_RunWarpStep2(void);
extern void Ov004_WaitForWarpStep2Bar(void);
extern void Ov004_WaitForWarpStep2Fade(void);
extern void Ov004_FadeInWarpStep2(void);
extern void Ov004_LoadWarpStep2(void);
extern void Ov004_OpenWarpStep2(void);
extern int Ov004_IsLidClosedInWarpStep2(void);
extern void Ov004_WaitForWarpStep3DialogClosed(void);
extern void Ov004_HandleWarpStep3DialogAnswer(void);
extern void Ov004_CheckWarpStep3(void);
extern void Ov004_LeaveWarpStep3(void);
extern void Ov004_FadeOutWarpStep3(void);
extern void Ov004_CloseWarpStep3(void);
extern void Ov004_HandleWarpStep3Answer(void);
extern void Ov004_UpdateWarpStep3(void);
extern void Ov004_ReadWarpStep3Input(void);
extern void Ov004_RunWarpStep3(void);
extern void Ov004_WaitForWarpStep3Bar(void);
extern void Ov004_WaitForWarpStep3Fade(void);
extern void Ov004_FadeInWarpStep3(void);
extern void Ov004_LoadWarpStep3(void);
extern void Ov004_OpenWarpStep3(void);
extern int Ov004_IsLidClosedInWarpStep3(void);
extern void Ov004_CountWarpDoneFrames(void);
extern void Ov004_LeaveWarpDone(void);
extern void Ov004_FadeOutWarpDone(void);
extern void Ov004_UpdateWarpDone(void);
extern void Ov004_RunWarpDone(void);
extern void Ov004_WaitForWarpDoneFade(void);
extern void Ov004_FadeInWarpDone(void);
extern void Ov004_LoadWarpDone(void);
extern void Ov004_OpenWarpDone(void);
extern void Ov004_WaitForWarpStep1DialogClosed(void);
extern void Ov004_HandleWarpStep1DialogAnswer(void);
extern void Ov004_CheckWarpStep1(void);
extern void Ov004_LeaveWarpStep1(void);
extern void Ov004_FadeOutWarpStep1(void);
extern void Ov004_CloseWarpStep1(void);
extern void Ov004_HandleWarpStep1Answer(void);
extern void Ov004_UpdateWarpStep1(void);
extern void Ov004_ReadWarpStep1Input(void);
extern void Ov004_RunWarpStep1(void);
extern void Ov004_WaitForWarpStep1Bar(void);
extern void Ov004_WaitForWarpStep1Fade(void);
extern void Ov004_FadeInWarpStep1(void);
extern void Ov004_LoadWarpStep1(void);
extern void Ov004_OpenWarpStep1(void);
extern int Ov004_IsLidClosedInWarpStep1(void);
extern void Ov004_WaitForAccessPointSearchDialogClosed(void);
extern void Ov004_HandleAccessPointSearchDialogAnswer(void);
extern void Ov004_LeaveAccessPointSearch(void);
extern void Ov004_FadeOutAccessPointSearch(void);
extern void Ov004_CloseAccessPointSearch(void);
extern void Ov004_HandleAccessPointSearchAnswer(void);
extern void Ov004_UpdateAccessPointSearch(void);
extern void Ov004_ReadAccessPointSearchInput(void);
extern void Ov004_CheckAccessPointSearch(void);
extern void Ov004_RunAccessPointSearch(void);
extern void Ov004_WaitForAccessPointSearchBar(void);
extern void Ov004_WaitForAccessPointSearchFade(void);
extern void Ov004_FadeInAccessPointSearch(void);
extern void Ov004_LoadAccessPointSearch(void);
extern void Ov004_OpenAccessPointSearch(void);
extern void Ov004_LightConnectionMenuChoice(void);
extern void Ov004_WaitForEraseSlotDialogClosed(void);
extern void Ov004_HandleEraseSlotDialogAnswer(void);
extern void Ov004_LightEraseSlotButton(void);
extern void Ov004_MoveConnectionMenuCursor(int direction);
extern void Ov004_ShowConnectionMenuCursor(void);
extern void Ov004_LeaveConnectionMenu(void);
extern void Ov004_FadeOutConnectionMenu(void);
extern void Ov004_CloseConnectionMenu(void);
extern void Ov004_HandleConnectionMenuAnswer(void);
extern void Ov004_UpdateConnectionMenu(void);
extern void Ov004_ReadConnectionMenuInput(void);
extern void Ov004_RunConnectionMenu(void);
extern void Ov004_WaitForConnectionMenuBar(void);
extern void Ov004_WaitForConnectionMenuFade(void);
extern void Ov004_FadeInConnectionMenu(void);
extern void Ov004_CreateConnectionMenuSprites(void);
extern void Ov004_LoadConnectionMenu(void);
extern void Ov004_OpenConnectionMenu(void);
extern void Ov004_LightSlotMenuChoice(void);
extern void Ov004_MoveSlotMenuCursor(int dir);
extern void Ov004_LeaveSlotMenu(void);
extern void Ov004_FadeOutSlotMenu(void);
extern void Ov004_CloseSlotMenu(void);
extern void Ov004_HandleSlotMenuAnswer(void);
extern void Ov004_UpdateSlotMenu(void);
extern void Ov004_ReadSlotMenuInput(void);
extern void Ov004_RunSlotMenu(void);
extern void Ov004_WaitForSlotMenuBar(void);
extern void Ov004_WaitForSlotMenuFade(void);
extern void Ov004_FadeInSlotMenu(void);
extern void Ov004_LoadSlotMenu(void);
extern void Ov004_OpenSlotMenu(void);
extern void Ov004_CheckConnectionTest(UiTask *task, void *arg);
extern void Ov004_LeaveConnectionTest(void);
extern void Ov004_WaitForConnectionTestFadeOut(void);
extern void Ov004_FadeOutConnectionTest(void);
extern void Ov004_HandleConnectionTestAnswer(void);
extern void Ov004_UpdateConnectionTest(void);
extern void Ov004_ReadConnectionTestInput(void);
extern void Ov004_RunConnectionTest(void);
extern void Ov004_WaitForConnectionTestFade(void);
extern void Ov004_FadeInConnectionTest(void);
extern void Ov004_StartConnectionTest(void);
extern void Ov004_LoadConnectionTest(void);
extern void Ov004_OpenConnectionTest(void);
extern void Ov004_CountTestDoneFrames(void);
extern void Ov004_LeaveTestDone(void);
extern void Ov004_FadeOutTestDone(void);
extern void Ov004_UpdateTestDone(void);
extern void Ov004_RunTestDone(void);
extern void Ov004_WaitForTestDoneFade(void);
extern void Ov004_FadeInTestDone(void);
extern void Ov004_LoadTestDone(void);
extern void Ov004_OpenTestDone(void);
extern void Ov004_LeaveSettingsSaved(void);
extern void Ov004_FadeOutSettingsSaved(void);
extern void Ov004_UpdateSettingsSaved(void);
extern void Ov004_ReadSettingsSavedInput(void);
extern void Ov004_RunSettingsSaved(void);
extern void Ov004_WaitForSettingsSavedFade(void);
extern void Ov004_FadeInSettingsSaved(void);
extern void Ov004_LoadSettingsSaved(void);
extern void Ov004_OpenSettingsSaved(void);
extern void Ov004_CountUsbDoneFrames(void);
extern void Ov004_LeaveUsbDone(void);
extern void Ov004_FadeOutUsbDone(void);
extern void Ov004_UpdateUsbDone(void);
extern void Ov004_RunUsbDone(void);
extern void Ov004_WaitForUsbDoneFade(void);
extern void Ov004_FadeInUsbDone(void);
extern void Ov004_LoadUsbDone(void);
extern void Ov004_OpenUsbDone(void);
extern void Ov004_LeaveUsbInsert(void);
extern void Ov004_FadeOutUsbInsert(void);
extern void Ov004_CloseUsbInsert(void);
extern void Ov004_HandleUsbInsertAnswer(void);
extern void Ov004_UpdateUsbInsert(void);
extern void Ov004_ReadUsbInsertInput(void);
extern void Ov004_RunUsbInsert(void);
extern void Ov004_WaitForUsbInsertBar(void);
extern void Ov004_WaitForUsbInsertFade(void);
extern void Ov004_FadeInUsbInsert(void);
extern void Ov004_LoadUsbInsert(void);
extern void Ov004_OpenUsbInsert(void);
extern void Ov004_WaitForUsbGrantedDialogClosed(void);
extern void Ov004_HandleUsbGrantedDialogAnswer(void);
extern void Ov004_WaitForUsbGrantDialogClosed(void);
extern void Ov004_HandleUsbGrantDialogAnswer(void);
extern void Ov004_HandleUsbGrantEvent(int mode);
extern void Ov004_LeaveUsbGrant(void);
extern void Ov004_FadeOutUsbGrant(void);
extern void Ov004_CloseUsbGrant(void);
extern void Ov004_HandleUsbGrantAnswer(void);
extern void Ov004_UpdateUsbGrant(void);
extern void Ov004_ReadUsbGrantInput(void);
extern void Ov004_RunUsbGrant(void);
extern void Ov004_WaitForUsbGrantBar(void);
extern void Ov004_WaitForUsbGrantFade(void);
extern void Ov004_FadeInUsbGrant(void);
extern void Ov004_LoadUsbGrant(void);
extern void Ov004_OpenUsbGrant(void);

/* ---- Palettes and maps ---- */

extern int Ov004_IsLidClosed(void);
extern void Ov004_SendPalettes(UiTask *task, void *arg);
extern void Ov004_LoadPalettes(const void *palette);
extern void Ov004_SendPalette(UiTask *task, void *arg);
extern UiTask *Ov004_LoadPalette(const void *palettes, int from, int to);
extern void Ov004_SendMap(UiTask *task, void *arg);
extern void Ov004_CopyToMap(const u16 *src, int x, int width, int rows);
extern void Ov004_MarkMapDirty(void);
extern void Ov004_FreeMap(void);
extern void Ov004_CreateMap(void *map);

/* ---- Scroll bar ---- */

extern void Ov004_PlaceScrollThumb(int position);
extern void Ov004_GetScrollBarRect(int part, UiRect *rect);
extern int Ov004_GetHeldScrollArrow(int unusedPart);
extern int Ov004_GetTouchedScrollPart(void);
extern void Ov004_JumpScrollBar(void);
extern void Ov004_PressScrollArrow(int state);
extern void Ov004_SetScrollSound(int position);
extern void Ov004_DragScrollBar(void);
extern void Ov004_UpdateScrollBar(UiTask *task, void *arg);

/* ---- Search for access points ---- */

extern void Ov004_LockScrollBar(void);
extern void Ov004_UnlockScrollBar(void);
extern void Ov004_SetScrollPosition(int position);
extern int Ov004_GetScrollEvent(void);
extern u8 Ov004_GetScrollPosition(void);
extern void Ov004_FreeScrollBar(void);
extern void Ov004_CreateScrollBar(int size, int length, u16 x, u16 y, int position);
extern void Ov004_CollectNetworks(ScanResults *result);
extern void Ov004_HandleNetworkScan(union WmEvent *event);
extern int Ov004_GetNetworks(Network **out);
extern int Ov004_StopNetworkScan(void);
extern int Ov004_ScanNetworks(void);
extern int Ov004_StartNetworkScan(void);
extern void Ov004_FreeNetworks(void);
extern void Ov004_AllocNetworks(void);

/* ---- Settings ---- */

extern u32 Ov004_ParseHexDigit(u32 c);
extern void Ov004_ParseAddress(const u8 *src, u8 *dst);
extern void Ov004_WriteSettingsPageAndSlotFlags(int index);
extern void Ov004_EraseAllSettings(void);
extern WirelessSettings *Ov004_GetSettings(void);
extern void Ov004_SaveAossProfile(const AossSettings *src);
extern void Ov004_SaveWarpProfile(const WarpSettings *src);
extern void Ov004_SaveProfile(void);
extern void Ov004_GetNetworkName(void *dst);
extern void Ov004_SetAutoDns(int value);
extern void Ov004_SetAutoAddress(int value);
extern void Ov004_FreeSettings(void);
extern void Ov004_LoadSettings(void);

/* ---- Sound ---- */

extern void Ov004_UpdateSound(UiTask *task, void *arg);
extern void Ov004_StopSound(void);
extern void Ov004_SetSoundPitch(int tracks, int pitch);
extern void Ov004_SetSoundVolume(int volume);
extern void Ov004_EndSound(void);
extern void Ov004_InitSound(void);

/* ---- Pictures of the upper screen ---- */

extern void Ov004_SendTopPicture(UiTask *task, void *arg);
extern void Ov004_ShowTopPicture(int picture);

/* ---- Sliding panel ---- */

extern int Ov004_IsStepBarNotClosing(void);
extern void Ov004_SlideStepsOut(UiTask *task, void *arg);
extern void Ov004_FoldStepsTo0(UiTask *task, void *arg);
extern void Ov004_FoldStepsTo1(UiTask *task, void *arg);
extern void Ov004_FoldStepsTo2(UiTask *task, void *arg);
extern void Ov004_FoldStepsTo3(UiTask *task, void *arg);
extern int Ov004_IsStepBarMoving(void);
extern void Ov004_ChangeStep(int step);
extern void Ov004_CloseStepBar(void);
extern void Ov004_StopStepBar(UiTask *task, void *arg);
extern void Ov004_UnfoldStepsTo4(UiTask *task, void *arg);
extern void Ov004_UnfoldStepsTo3(UiTask *task, void *arg);
extern void Ov004_UnfoldStepsTo2(UiTask *task, void *arg);
extern void Ov004_UnfoldStepsTo1(UiTask *task, void *arg);
extern void Ov004_SlideStepsIn(UiTask *task, void *arg);
extern void Ov004_OpenStepBar(int step);
extern void Ov004_ReportUsbConnectors(UiTask *task, void *arg);

/* ---- Search for Nintendo's USB connector ---- */

extern void Ov004_DetectUsbRegistration(ScanResults *scan);
extern void Ov004_CollectUsbConnectors(ScanResults *results);
extern void Ov004_HandleUsbScan(union WmEvent *event);
extern void Ov004_SetUsbSearchCallback(UsbApCallback callback);
extern BOOL Ov004_StopUsbSearch(void);
extern BOOL Ov004_ScanUsbConnectors(void);
extern int Ov004_StartUsbSearch(UsbApCallback callback);

/* ---- Dialog ---- */

extern void Ov004_FreeSetupDialog(UiTask *task, void *arg);
extern void Ov004_BrightenBehindSetupDialog(UiTask *task, void *arg);
extern void Ov004_SlideSetupDialogOut(UiTask *task, void *arg);
extern void Ov004_WaitBeforeSetupDialogSlidesOut(UiTask *obj, void *arg);
extern void Ov004_LightSetupDialogButton(int i);
extern void Ov004_HideEntriesOffScreen(UiSprite *sprite, int top);
extern void Ov004_PlaceSetupDialog(int y);
extern void Ov004_UpdateTimedSetupDialog(UiTask *task, void *arg);
extern void Ov004_UpdateSetupDialog(UiTask *task, void *arg);
extern void Ov004_SlideSetupDialogIn(UiTask *task, void *arg);
extern void Ov004_DimBehindSetupDialog(UiTask *task, void *arg);
extern int Ov004_IsSetupDialogOpen(void);
extern int Ov004_GetSetupDialogAnswer(void);
extern void Ov004_CloseSetupDialog(void);
extern void Ov004_OpenSetupDialog(int message, int layout, BOOL dims, int index, int digit);

/* ---- Wireless: sending the program ---- */

extern u16 Ov004_FindMbChild(const u8 *macAddress);
extern DownloadPeer *Ov004_GetMbChildInfo(int index);
extern int Ov004_GetMbChildState(int idx);
extern u16 Ov004_GetMbChildBitmap(int index);
extern void Ov004_SetMbState(u16 value);
extern void Ov004_HandleMbChildEvent(u16 aid, int state, void *arg);
extern void Ov004_CancelMb(void);
extern void Ov004_BootMbChildren(void);
extern int Ov004_AreMbChildrenBootable(void);
extern void Ov004_StartMbDownloads(void);
extern void Ov004_StartMbDownload(u16 id);
extern void Ov004_KickMbChild(u16 id);
extern void Ov004_AcceptMbChild(u16 id);
extern int Ov004_RegisterMbGame(const MbProgram *in);
extern void Ov004_StartMb(const MbProgram *a, u16 b);
extern void Ov004_InitMb(u32 gameGroup, u32 groupId);
extern void Ov004_InitMbWork(DownloadHost *work);
extern int Ov004_EndWh(void);
extern void Ov004_FinalizeWh(void);
extern void Ov004_ResetWh(void);

/* ---- Wireless helper ---- */

extern int Ov004_StepWhDataSharing(void *ownData);
extern void *Ov004_GetWhSharedData(int aid);
extern void Ov004_SetWhChildAdmissionCallback(int (*allowJoin)(HostNotice *notice));
extern int Ov004_OpenWhParent(int mode, u16 groupId, u16 channel);
extern void Ov004_HandleWhInitialized(WmEvent *event);
extern int Ov004_StartWhDriver(void);
extern void Ov004_HandleWhIndication(union WmEvent *event);
extern int Ov004_InitializeWh(void);
extern s16 Ov004_PickWhChannel(u16 mask);
extern u16 Ov004_ChooseWhQuietChannel(void);
extern int Ov004_MeasureWhChannel(WmCallback callback, int channel);
extern void Ov004_HandleWhChannelMeasured(WmEvent *event);
extern int Ov004_MeasureNextWhChannel(u16 channel);
extern BOOL Ov004_StartWhChannelSearch(void);
extern int Ov004_GetWhState(void);
extern u16 Ov004_GetWhConnectedMask(void);
extern void Ov004_SetWhGameId(int value);
extern void Ov004_HandleWhEnded(union WmEvent *event);
extern void Ov004_HandleWhReset(WmEvent *event);
extern int Ov004_StartWhReset(void);
extern void Ov004_HandleWhDisconnected(WmEvent *arg);
extern int Ov004_DisconnectWh(void);
extern void Ov004_HandleWhChildMpEnded(WmEvent *event);
extern int Ov004_EndWhChildMp(void);
extern int Ov004_EndWhChildKeySharing(void);
extern void Ov004_HandleWhParentEnded(union WmEvent *event);
extern int Ov004_EndWhParent(void);
extern void Ov004_HandleWhParentMpEnded(WmEvent *event);
extern int Ov004_EndWhParentMp(void);
extern int Ov004_EndWhParentKeySharing(void);
extern int Ov004_StartWhKeySharing(void);
extern void Ov004_HandleWhMpEvent(WmEvent *event);
extern int Ov004_StartWhMp(void);
extern void Ov004_HandleWhParentEvent(union WmEvent *event);
extern int Ov004_StartWhParent(void);
extern void Ov004_HandleWhWepKeySet(WmEvent *event);
extern int Ov004_SetWhWepKey(void);
extern void Ov004_HandleWhParentParamSet(union WmEvent *event);
extern int Ov004_SetWhParentParam(void);
extern void Ov004_InitWhWork(RadioSession *session);

/* ---- Moving the settings: the link ---- */

extern int Ov004_GetMoveReply(void);
extern void Ov004_HandleMovePackets(void);
extern void Ov004_ExchangeMovePackets(u16 command, u16 block, const void *data);
extern void Ov004_ClearMoveBuffers(void);
extern int Ov004_AcceptMoveChild(HostNotice *notice);
extern int Ov004_EndMoveWireless(void);
extern void Ov004_SetMoveDone(void);
extern void Ov004_StepMoveExchange(void);
extern void Ov004_StartMoveExchange(void);
extern void Ov004_StepMoveDownload(void);
extern void Ov004_StartMoveDownload(void);
extern void Ov004_StepMoveChannelSearch(void);
extern PlayerLabel *Ov004_GetMoveChildInfo(void);
extern void Ov004_PollMoveStateChange(u8 *state, u8 *changed);
extern void Ov004_StepMove(void);
extern int Ov004_AcceptMoveConsole(void);
extern int Ov004_StartMove(void);
extern void Ov004_ResetMove(void);
extern int Ov004_StopMove(void);
extern void Ov004_InitMove(ShareWork *work, const MoveOptions *params);

/* ---- Files ---- */

extern int Ov004_HasSuffix(const char *text, const char *suffix, int length);
extern void Ov004_FreeFile(void *file);
extern void *Ov004_LoadFile(const char *path, u32 *outSize, int align);
extern int Ov004_FailArchiveWrite(void);
extern void Ov004_EndArchiveRead(void *archive);
extern int Ov004_ReadArchive(void *archive, void *dst, u32 offset, u32 size);
struct FsFile;
extern int Ov004_HandleArchiveCommand(struct FsFile *file, int command);
extern void Ov004_CloseArchive(void);
extern void Ov004_OpenArchive(void);

/* ---- Sprites ---- */

extern void Ov004_GetSpritePosition(UiSprite *sprite, int index, int *x, int *y);
extern void Ov004_SetSpritePalette(UiSprite *sprite, int index, int mode, int palette);
extern u8 Ov004_GetSpriteEntryCount(UiSprite *sprite);
extern void Ov004_FreeSpriteLists(void);
extern void Ov004_InitSpriteLists(void);
extern void Ov004_FreeCells(int display);
extern void Ov004_LoadCells(int display, const char *path);

/* ---- Pools ---- */

extern void *Ov004_TakeFromPool(UiPool *pool);
extern void Ov004_ReturnToPool(UiPool *pool, void *item);
extern void Ov004_FreePool(UiPool *pool);
extern UiPool *Ov004_CreateFilledPool(int count, void *objects, int size);
extern UiPool *Ov004_CreateEmptyPool(int count);

/* ---- Fades ---- */

extern void Ov004_UpdateDelay(UiTask *task, void *arg);
extern BOOL Ov004_StartDelay(int frames);
extern void Ov004_UpdateFade(UiTask *task, void *arg);
extern BOOL Ov004_StartFade(int kind, int display, int layers, int frames);
extern int Ov004_IsFadeOrDelayRunning(int display);
extern void Ov004_FreeFades(void);
extern void Ov004_InitFades(void);

/* ---- Text ---- */

extern void Ov004_ArrangeCanvasSprite(UiCanvas *canvas, int x, int y, UiSprite *sprite,
                                      int priority);
extern void Ov004_ClearCanvas(UiCanvas *canvas, int color);
extern void Ov004_DrawSpacedText(UiCanvas *canvas, int x, int y, int color, int pitch,
                                 const u16 *text, int fontIndex);
extern void Ov004_DrawCharacter(TileSurface *canvas, int x, int y, int color, u16 character,
                                int font);
extern void Ov004_DrawText(UiCanvas *canvas, int x, int y, int color, int flags, const u16 *text);
extern void Ov004_FreeDisplayCanvas(int display);
extern void Ov004_FreeCanvas(UiCanvas *canvas);
extern void Ov004_SendCanvas(UiTask *task, void *arg);
extern void Ov004_FreeSpriteCanvas(UiCanvas *canvas);
extern UiCanvas *Ov004_CreateSpriteCanvas(int display, int width, int height, int fromStart,
                                          int *entryCount, int font);
extern void Ov004_FreeFonts(void);
extern void Ov004_LoadFonts(void);

/* ---- Rectangles, windows, layers ---- */

extern void Ov004_SetRect(int left, int top, int right, int bottom, UiRect *out);
extern void Ov004_SetPoint(u16 x, u16 y, UiPoint *out);
extern void Ov004_SetWindowRect(int display, int window, const UiRect *rect);
extern void Ov004_HideLayers(int display, int planes);
extern void Ov004_ShowLayers(int display, int planes);

/* ---- Heap ---- */

extern void *Ov004_AllocMemory(u32 size, int align);
extern void Ov004_DestroyHeap(void);
extern void Ov004_CreateHeap(void *memory);

/* ---- Keys and stylus ---- */

extern void Ov004_UpdateScreenPower(void);
extern BOOL Ov004_IsRectReleased(const UiRect *rect);
extern BOOL Ov004_IsRectRepeated(const UiRect *rect);
extern void Ov004_ReadStylus(void);
extern void Ov004_ReadKeys(void);
extern void Ov004_ReadInput(void);
extern void Ov004_EndInput(void);
extern void Ov004_InitInput(void);

/* ---- Interrupts ---- */

extern void Ov004_HandleVBlank(void);
extern void Ov004_RestoreIrqMaskAndVBlankHandler(void);
extern void Ov004_InitInterrupts(void);

/* ---- Lists ---- */

extern void Ov004_AddFirstNode(UiList *list, void *node);
extern void Ov004_AddLastNode(UiList *list, void *node);
extern void Ov004_InsertNode(void *before, void *item);
extern void Ov004_RemoveNode(void *item);
extern void Ov004_FreeList(UiList *list);
extern UiList *Ov004_CreateList(void);

/* ---- Sprite memory ---- */

extern UiOam *Ov004_GetOamEntry(int display, int index);
extern void Ov004_FreeOamEntry(UiOam *oam);
extern UiOam *Ov004_AllocOamEntry(int display, const UiOam *src);
extern void Ov004_FreeOam(void);
extern void Ov004_SendOam(UiTask *task, void *arg);
extern void Ov004_InitOam(void);

/* ---- Tiles for text ---- */

extern void Ov004_FreeTiles(UiTiles *tiles);
extern UiTiles *Ov004_AllocTiles(int display, int size, int fromStart, int *outTile);
extern void Ov004_InitTiles(void);

/* ---- Rest of the hardware ---- */

extern int Ov004_GetBoundedLength(const u8 *text, int max);
extern int Ov004_ResetPowerLed(void);
extern void Ov004_UpdatePowerLed(void);
extern void Ov004_ClearVideoMemory(void);
extern void Ov004_RestoreVideoBanks(void);
extern void Ov004_SaveVideoBanks(void);

/* ---- Tasks ---- */

extern void Ov004_EnableTasks(int list, u8 enabled);
extern void Ov004_FreeTask(int list, UiTask *task);
extern void Ov004_RemoveTaskNow(int list, UiTask *task);
extern void Ov004_SetTaskFunc(UiTask *task, UiTaskFunc func);
extern UiTask *Ov004_InsertTask(int list, UiTaskFunc func, void *arg, u8 priority, u8 ownsArg);
extern void Ov004_RunTasks(int list);
extern void Ov004_FreeTasks(void);
extern void Ov004_InitTasks(void);

#endif /* OV004_WIFI_FUNCTIONS_H */
