/* Dwc_JoinFriend: join the match of a friend who waits for players. Return 0 if this console is not
 * logged in or busy. If the friend does not wait or has no place left, the callback gets the error
 * at once. */
#include "../game/dwc_session.h"

extern char data_020ff838[];        /* "SCM": how many players the host wants */
extern char gDwcStatusPlayerCountKey[];        /* "SCN": how many there are */
extern char gDwcOnlineEmptyStatusText[];        /* an empty text */

extern void Dwc_ClearConnections(void);
extern int DwcFriends_GetFriendProfileId(int friendIndex);
extern int Gp_IsBuddy(GpConnection **gp, int profileId);
extern int Gp_GetBuddyIndex(GpConnection **gp, int profileId, int *index);
extern int Gp_GetBuddyStatus(GpConnection **gp, int index, GpBuddyStatus *status);
extern int Dwc_ReadDelimitedValue(char *key, char *value, char *text, int separator);
extern unsigned int strtoul(const char *text, char **end, int base);
extern void DwcMatch_StartFriendJoin(int profileId, DwcMatchedCallback callback, void *arg,
                                     DwcNewPeerCallback newPeerCallback, void *newPeerArg);
extern void Dwc_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
                                  int friendIndex, void *unused);
extern int DwcFriends_SetPresence(int status, char *statusText, char *location);

int Dwc_JoinFriend(int friendIndex, DwcFriendMatchCallback callback, int arg,
                   DwcNewPeerCallback newPlayerCallback, void *newPlayerArg) {
    int buddyIndex = -1;
    char number[4];
    GpBuddyStatus status;
    int profileId;
    int error;
    unsigned char maxPlayers;
    unsigned char playerCount;

    if (Dwc_HasError() != 0 || gDwcControl->state != DWC_SESSION_ONLINE) {
        return 0;
    }
    Dwc_ClearConnections();
    gDwcControl->friendMatchCallback = callback;
    gDwcControl->friendMatchArg = arg;
    Dwc_SetSessionState(DWC_SESSION_MATCHING);
    profileId = DwcFriends_GetFriendProfileId(friendIndex);
    if (profileId == 0 || Gp_IsBuddy(&gDwcControl->gp, profileId) == 0) {
        error = DWC_ERROR_NOT_HOSTING;
    } else {
        Gp_GetBuddyIndex(&gDwcControl->gp, profileId, &buddyIndex);
        Gp_GetBuddyStatus(&gDwcControl->gp, buddyIndex, &status);
        if (status.status != DWC_PRESENCE_HOSTING) {
            error = DWC_ERROR_NOT_HOSTING;
        } else {
            number[0] = '0';
            Dwc_ReadDelimitedValue(data_020ff838, number, status.statusText, '/');
            maxPlayers = strtoul(number, 0, 10);
            Dwc_ReadDelimitedValue(gDwcStatusPlayerCountKey, number, status.statusText, '/');
            playerCount = strtoul(number, 0, 10);
            if (playerCount == maxPlayers) {
                error = DWC_ERROR_HOST_FULL;
            } else {
                DwcMatch_StartFriendJoin(profileId, Dwc_HandleMatchResult, 0, newPlayerCallback,
                                         newPlayerArg);
                return 1;
            }
        }
    }
    Dwc_SetError(error, 0);
    gDwcControl->friendMatchCallback(error, 0, 1, 0, 0, gDwcControl->friendMatchArg);
    if (gDwcControl != 0 && gDwcControl->state == DWC_SESSION_MATCHING) {
        Dwc_SetSessionState(DWC_SESSION_ONLINE);
        DwcFriends_SetPresence(DWC_PRESENCE_ONLINE, gDwcOnlineEmptyStatusText, 0);
    }
    return 1;
}
