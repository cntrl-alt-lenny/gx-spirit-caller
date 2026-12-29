/* Link_IsConnected — mode dispatch (1,2) */
#include "../game/wifi_link.h"

extern int Wireless_IsConnected(void);
extern int gWifiExchangeStarted;

int Link_IsConnected(void) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_IsConnected();
    case 2:
        if (gWifiExchangeStarted != 0) {
            if (Dwc_GetPlayerCount() >= 2) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
