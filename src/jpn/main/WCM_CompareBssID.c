#include "../game/wireless_scan.h"

int WCM_CompareBssID(const unsigned char *a, const unsigned char *b) {
    int i;

    for (i = 0; i < 6; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}
