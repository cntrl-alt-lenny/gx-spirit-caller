#include "../game/wifi_session.h"

extern int DwcMatch_SetMatchOption(int option, void *value, int size);

/* After `timeout` ms a match may start with as few as `minPlayers` players. The session is not
 * used. */
void Wifi_SetSearchOption(WifiSession *session, int minPlayers, int timeout) {
    struct {
        unsigned char isEnabled;
        unsigned char minPlayers;
        int timeout;
    } option;

    option.minPlayers = minPlayers;
    option.timeout = timeout;
    option.isEnabled = 1;
    DwcMatch_SetMatchOption(0, &option, sizeof(option));
}
