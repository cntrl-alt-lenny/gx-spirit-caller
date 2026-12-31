#include "../ov004_wifi_task.h"

extern int Ov004_SayUserInfoErased(WifiTask *task);
extern int Ov004_ShowEsrbNotice(WifiTask *task);
extern int Ov004_AskToSaveUserInfo(WifiTask *task);
extern void Ov004_CheckConsole(WifiTask *task);
extern int Ov004_SayUserInfoDiffers(WifiTask *task);
extern int Ov004_AskToUpdate(WifiTask *task);
extern int Ov004_SayFriendCodeChanges(WifiTask *task);
extern int Ov004_AskAgainToUpdate(WifiTask *task);
extern int Ov004_AskToConnect(WifiTask *task);
extern int Ov004_ConnectToWifi(WifiTask *task);
extern void Ov004_ConnectFirstTime(WifiTask *task);
extern void Ov004_SaveUserInfo(WifiTask *task);
extern void Ov004_SayUserInfoSaved(WifiTask *task);
extern void Ov004_WaitThenLeave(WifiTask *task);
extern void Ov004_WaitForLeaveDelay(WifiTask *task);
extern void Ov004_StartLogin(WifiTask *task);
extern void Ov004_WaitForLogin(WifiTask *task);
extern void Ov004_SayNameRefused(WifiTask *task);
extern void Ov004_FormatFriendCode(WifiTask *task);
extern void Ov004_WifiUnused19(void);
extern void Ov004_WifiUnused20(void);
extern void Ov004_WifiUnused21(void);
extern void Ov004_WifiUnused22(void);
extern void Ov004_UpdateFriends(WifiTask *task);
extern void Ov004_WaitForSearchMenu(WifiTask *task);
extern int Ov004_SayNoFriends(WifiTask *task);
extern void Ov004_WifiUnused26(void);
extern void Ov004_SearchForOpponent(WifiTask *task);
extern void Ov004_WaitForFriend(WifiTask *task);
extern void Ov004_WaitForFriendChoice(WifiTask *task);
extern void Ov004_ConnectToFriend(WifiTask *task);
extern void Ov004_SayCancelled(WifiTask *task);
extern void Ov004_ExchangeWithOpponent(WifiTask *task);
extern void Ov004_ExchangeForNextDuel(WifiTask *task);
extern void Ov004_Disconnect(WifiTask *task);
extern void Ov004_Wait(WifiTask *task);
extern void Ov004_AskToDisconnect(WifiTask *task);
extern void Ov004_LeaveForDuelOrDeck(WifiTask *task);
extern void Ov004_WaitThenGoToMenu(WifiTask *task);
extern void Ov004_HandleError(WifiTask *task);
extern void Ov004_HandleFatalError(WifiTask *task);
extern void Ov004_LeaveWifi(WifiTask *task);

WifiStateHandler gOv004_WifiStates[42] = {
    { .poll = Ov004_SayUserInfoErased },
    { .poll = Ov004_ShowEsrbNotice },
    { .poll = Ov004_AskToSaveUserInfo },
    { .run = Ov004_CheckConsole },
    { .poll = Ov004_SayUserInfoDiffers },
    { .poll = Ov004_AskToUpdate },
    { .poll = Ov004_SayFriendCodeChanges },
    { .poll = Ov004_AskAgainToUpdate },
    { .poll = Ov004_AskToConnect },
    { .poll = Ov004_ConnectToWifi },
    { .run = Ov004_ConnectFirstTime },
    { .run = Ov004_SaveUserInfo },
    { .run = Ov004_SayUserInfoSaved },
    { .run = Ov004_WaitThenLeave },
    { .run = Ov004_WaitForLeaveDelay },
    { .run = Ov004_StartLogin },
    { .run = Ov004_WaitForLogin },
    { .run = Ov004_SayNameRefused },
    { .run = Ov004_FormatFriendCode },
    { .unused = Ov004_WifiUnused19 },
    { .unused = Ov004_WifiUnused20 },
    { .unused = Ov004_WifiUnused21 },
    { .unused = Ov004_WifiUnused22 },
    { .run = Ov004_UpdateFriends },
    { .run = Ov004_WaitForSearchMenu },
    { .poll = Ov004_SayNoFriends },
    { .unused = Ov004_WifiUnused26 },
    { .run = Ov004_SearchForOpponent },
    { .run = Ov004_WaitForFriend },
    { .run = Ov004_WaitForFriendChoice },
    { .run = Ov004_ConnectToFriend },
    { .run = Ov004_SayCancelled },
    { .run = Ov004_ExchangeWithOpponent },
    { .run = Ov004_ExchangeForNextDuel },
    { .run = Ov004_Disconnect },
    { .run = Ov004_Wait },
    { .run = Ov004_AskToDisconnect },
    { .run = Ov004_LeaveForDuelOrDeck },
    { .run = Ov004_WaitThenGoToMenu },
    { .run = Ov004_HandleError },
    { .run = Ov004_HandleFatalError },
    { .run = Ov004_LeaveWifi },
};
