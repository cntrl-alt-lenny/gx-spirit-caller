#include "../game/wifi_link.h"

extern int Wireless_Receive(int channel, unsigned short *out);

int Link_Receive(int channel, void *out) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_Receive(channel, out);
    case 2:
        return Wifi_Receive(channel, out);
    }
    return 0;
}
