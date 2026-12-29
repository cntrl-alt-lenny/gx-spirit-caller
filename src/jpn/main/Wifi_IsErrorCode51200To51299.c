#include "../game/wifi_error.h"

int Wifi_IsErrorCode51200To51299(int unused, int code) {
    if (code >= 51200) {
        if (code <= 51299) {
            return 1;
        }
    }
    return 0;
}
