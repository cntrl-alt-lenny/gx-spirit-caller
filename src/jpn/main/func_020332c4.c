#include "../game/dwc_connections.h"
#include "../game/wifi_session.h"

/* Starts to connect to the internet. With `useServer2` the login goes to authentication server 2.
 * Always returns 0. */
int Wifi_StartConnection(WifiSession *session, int useServer2) {
    Dwc_InitDefaultConnection(&session->link);
    if (useServer2 != 0) {
        Dwc_SelectAuthServer(2);
    }
    Dwc_StartConnection();
    return 0;
}
