#include "../game/wireless_scan.h"
#include "../game/library_objects.h"

extern WcmWork *gWcmWork;

void WcmInitOption(void) {
    gWcmWork->option = WCM_OPTION_DEFAULT;
}
