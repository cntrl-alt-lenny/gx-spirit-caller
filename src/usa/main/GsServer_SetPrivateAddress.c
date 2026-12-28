/* GsServer_SetPrivateAddress: leaf two-field setter. Store int arg at +0x8,
 * store halfword arg at +0xc. */

#include "../game/server_browser.h"

void GsServer_SetPrivateAddress(GsServer *p, int a, unsigned short b) {
    p->privateAddress = a;
    p->privatePort = b;
}
