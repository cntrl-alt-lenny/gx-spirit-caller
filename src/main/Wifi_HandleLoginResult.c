#include "game/wifi_session.h"

extern int DwcAuth_GetSuccessKind(void);         /* the login server's verdict on the name */
extern unsigned long long DWC_CreateFriendKey(DwcUserData *userData);
/* The callback is for when a friend has accepted too. */
extern int DwcFriends_SetCallbackAndContext(int callback, int context);
extern int DwcFriends_SetCallbackPair(void (*unk54)(int, int, void *, int),
                         void (*unk58)(int, int, int, int, void *));

extern void Wifi_HandleFriendConfirmed(int friendIndex, WifiSession *session);
extern void Wifi_ForwardFirstFriendCallback(int a, int b, void *session, int unused);
extern void Wifi_ForwardSecondFriendCallback(int a, int b, int c, int d, void *session);

/* The end of the login: keeps the profile ID and the friend code, then brings the friends up to
 * date and tells the game. `arg` is the session. */
void Wifi_HandleLoginResult(int error, int profileId, int arg) {
    WifiSession *session = (WifiSession *)arg;
    WifiPlayer *player;
    unsigned long long friendCode;
    unsigned int low;

    if (Wifi_CaptureError(session) != 0) {
        return;
    }
    player = &session->player;
    player->profileId = profileId;
    session->nameState = DwcAuth_GetSuccessKind();
    friendCode = DWC_CreateFriendKey(&player->userData);
    session->player.friendCodeLow = (unsigned int)friendCode;
    player->friendCodeHigh = (unsigned int)(friendCode >> 32);
    low = session->player.friendCodeLow;
    if ((unsigned int)(friendCode >> 32) == 0 && low == 0) {
        return;
    }
    DwcFriends_SetCallbackAndContext((int)Wifi_HandleFriendConfirmed, (int)session);
    Wifi_StartFriendSync(session);
    DwcFriends_SetCallbackPair(Wifi_ForwardFirstFriendCallback, Wifi_ForwardSecondFriendCallback);
    if (session->loginCallback != 0) {
        session->loginCallback(profileId);
    }
}
