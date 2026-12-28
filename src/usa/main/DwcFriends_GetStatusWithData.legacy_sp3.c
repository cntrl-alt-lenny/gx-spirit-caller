#include "../game/dwc_session.h"

extern int Dwc_DecodeBase64Variant(const char *text, unsigned int length, char *data,
                                   unsigned int size);

/* Like DwcFriends_GetFriendStatus, but the game's own text comes back as the data that is coded in
 * it. *size becomes the length of the data (0 for an empty text), or -1 if the status is 0 or the
 * text has a length that cannot be decoded; data may be 0. */
int DwcFriends_GetStatusWithData(DwcRecord *friendRecord, char *maxPlayers, char *playerCount,
                                 char *data, int *size) {
    char location[0x100];
    int status = DwcFriends_GetFriendStatus(friendRecord, maxPlayers, playerCount, location);

    if (status == 0) {
        *size = -1;
        return status;
    }
    *size = Dwc_DecodeBase64Variant(location, func_020aace8(location), 0, 0);
    if (data == 0 || *size == -1) {
        return status;
    }
    Dwc_DecodeBase64Variant(location, func_020aace8(location), data, *size);
    return status;
}
