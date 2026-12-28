/* DwcFriends_GetFriendStatus: return a friend's DWC_PRESENCE_ status, and give the game's own text for it. If
 * the friend waits for players, also give how many the match wants and has; if not, these become 0.
 * maxPlayers, playerCount and location may be 0; friendRecord may not. */
#include "../game/dwc_session.h"
#include <runtime/string.h>

extern char gDwcStatusMaxPlayersKey[];        /* "SCM" */
extern char gDwcFriendsPlayerCountKey[];        /* "SCN" */

extern int DwcFriends_GetBuddyStatus(DwcRecord *friendRecord, GpBuddyStatus *status);
extern int Dwc_ReadDelimitedValue(char *key, char *value, char *text, int separator);
extern unsigned int strtoul(const char *text, char **end, int base);

unsigned char DwcFriends_GetFriendStatus(DwcRecord *friendRecord, char *maxPlayers, char *playerCount,
                            char *location) {
    /* In one structure, because the original has one block of this size on the stack. */
    struct {
        char number[4];
        GpBuddyStatus status;
        int unk214;
    } local;

    if (DwcFriends_GetBuddyStatus(friendRecord, &local.status) != 0) {
        if (local.status.status == DWC_PRESENCE_HOSTING) {
            if (maxPlayers != 0) {
                if (Dwc_ReadDelimitedValue(gDwcStatusMaxPlayersKey, local.number, local.status.statusText,
                                           '/') <= 0) {
                    *maxPlayers = 0;
                } else {
                    *maxPlayers = strtoul(local.number, 0, 10);
                }
            }
            if (playerCount != 0) {
                if (Dwc_ReadDelimitedValue(gDwcFriendsPlayerCountKey, local.number, local.status.statusText,
                                           '/') <= 0) {
                    *playerCount = 0;
                } else {
                    *playerCount = strtoul(local.number, 0, 10);
                }
            }
        } else {
            if (maxPlayers != 0) {
                *maxPlayers = 0;
            }
            if (playerCount != 0) {
                *playerCount = 0;
            }
        }
        if (location != 0) {
            strcpy(location, local.status.location);
        }
        return local.status.status;
    }
    if (maxPlayers != 0) {
        *maxPlayers = 0;
    }
    if (playerCount != 0) {
        *playerCount = 0;
    }
    return 0;
}
