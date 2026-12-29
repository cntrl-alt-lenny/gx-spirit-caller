#include "../game/wireless_scan.h"

int WCM_SearchAsync(const unsigned char *a, const unsigned char *b, unsigned int options) {
    if (a == 0 || b == 0) {
        return WCM_EndSearchAsync();
    }
    return WCM_BeginSearchAsync((void *)a, (void *)b, options);
}
