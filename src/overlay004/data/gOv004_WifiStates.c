/* The functions of the Wi-Fi connection, by state. */
extern char Ov004_SayUserInfoErased;
extern char Ov004_ShowEsrbNotice;
extern char Ov004_AskToSaveUserInfo;
extern char Ov004_CheckConsole;
extern char Ov004_SayUserInfoDiffers;
extern char Ov004_AskToUpdate;
extern char Ov004_SayFriendCodeChanges;
extern char Ov004_AskAgainToUpdate;
extern char Ov004_AskToConnect;
extern char Ov004_ConnectToWifi;
extern char Ov004_ConnectFirstTime;
extern char Ov004_SaveUserInfo;
extern char Ov004_SayUserInfoSaved;
extern char Ov004_WaitThenLeave;
extern char Ov004_WaitEightFramesThenLeave;
extern char Ov004_StartLogin;
extern char Ov004_WaitForLogin;
extern char Ov004_SayNameRefused;
extern char Ov004_FormatFriendCode;
extern char Ov004_WifiUnused19;
extern char Ov004_WifiUnused20;
extern char Ov004_WifiUnused21;
extern char Ov004_WifiUnused22;
extern char Ov004_UpdateFriends;
extern char Ov004_WaitForSearchMenu;
extern char Ov004_SayNoFriends;
extern char Ov004_WifiUnused26;
extern char Ov004_SearchForOpponent;
extern char Ov004_WaitForFriend;
extern char Ov004_WaitForFriendChoice;
extern char Ov004_ConnectToFriend;
extern char Ov004_SayCancelled;
extern char Ov004_ExchangeWithOpponent;
extern char Ov004_ExchangeForNextDuel;
extern char Ov004_Disconnect;
extern char Ov004_Wait;
extern char Ov004_AskToDisconnect;
extern char Ov004_LeaveForDuel;
extern char Ov004_WaitThenGoToMenu;
extern char Ov004_HandleError;
extern char Ov004_HandleFatalError;
extern char Ov004_LeaveWifi;

void *gOv004_WifiStates[42] = {
    &Ov004_SayUserInfoErased,
    &Ov004_ShowEsrbNotice,
    &Ov004_AskToSaveUserInfo,
    &Ov004_CheckConsole,
    &Ov004_SayUserInfoDiffers,
    &Ov004_AskToUpdate,
    &Ov004_SayFriendCodeChanges,
    &Ov004_AskAgainToUpdate,
    &Ov004_AskToConnect,
    &Ov004_ConnectToWifi,
    &Ov004_ConnectFirstTime,
    &Ov004_SaveUserInfo,
    &Ov004_SayUserInfoSaved,
    &Ov004_WaitThenLeave,
    &Ov004_WaitEightFramesThenLeave,
    &Ov004_StartLogin,
    &Ov004_WaitForLogin,
    &Ov004_SayNameRefused,
    &Ov004_FormatFriendCode,
    &Ov004_WifiUnused19,
    &Ov004_WifiUnused20,
    &Ov004_WifiUnused21,
    &Ov004_WifiUnused22,
    &Ov004_UpdateFriends,
    &Ov004_WaitForSearchMenu,
    &Ov004_SayNoFriends,
    &Ov004_WifiUnused26,
    &Ov004_SearchForOpponent,
    &Ov004_WaitForFriend,
    &Ov004_WaitForFriendChoice,
    &Ov004_ConnectToFriend,
    &Ov004_SayCancelled,
    &Ov004_ExchangeWithOpponent,
    &Ov004_ExchangeForNextDuel,
    &Ov004_Disconnect,
    &Ov004_Wait,
    &Ov004_AskToDisconnect,
    &Ov004_LeaveForDuel,
    &Ov004_WaitThenGoToMenu,
    &Ov004_HandleError,
    &Ov004_HandleFatalError,
    &Ov004_LeaveWifi,
};
