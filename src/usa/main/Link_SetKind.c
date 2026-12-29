/* Link_SetKind: write u32 at gLinkKind+0x0. */

#include "../game/wifi_data.h"
#include "../game/wifi_link.h"

void Link_SetKind(int p) {
    gLinkKind = p;
}
