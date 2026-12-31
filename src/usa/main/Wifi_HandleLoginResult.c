#include "../game/dwc_friends.h"
#include "../game/friend_key.h"
#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

extern int DwcAuth_GetSuccessKind(void);         /* the login server's verdict on the name */
/* The callback is for when a friend has accepted too. */
extern int DwcFriends_SetCallbackAndContext(void (*callback)(int friendIndex, int arg), int arg);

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
    DwcFriends_SetCallbackAndContext((void (*)(int, int))Wifi_HandleFriendConfirmed, (int)session);
    Wifi_StartFriendSync(session);
    DwcFriends_SetCallbackPair(Wifi_ForwardFirstFriendCallback, Wifi_ForwardSecondFriendCallback);
    if (session->loginCallback != 0) {
        session->loginCallback(profileId);
    }
}
