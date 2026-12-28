#include "../game/wifi_session.h"

extern int Wifi_LogOut(WifiSession *session);
extern void Wifi_CloseConnection(void *session);
extern void Dwc_ClearError(void);

/* Ends what the last error has made useless (type 3: the login, 6: the connection too), then
 * forgets the error. All types are listed: the original has a jump table. */
void Wifi_CleanUpAndClearError(WifiSession *session) {
    switch (session->errorType) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        Wifi_LogOut(session);
        break;
    case 4:
    case 5:
        break;
    case 6:
        Wifi_LogOut(session);
        Wifi_CloseConnection(session);
        break;
    case 7:
        break;
    }
    session->error = 0;
    session->errorCode = 0;
    session->errorType = 0;
    Dwc_ClearError();
}
