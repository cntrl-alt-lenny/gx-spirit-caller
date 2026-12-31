/* The second byte of the connection data identifies the player. */

#include "../game/dwc_session.h"
#include "../game/dwc_slots.h"
#include "../game/datagrams.h"

struct Gt2Connection;

struct Gt2Connection *Dwc_FindPlayerConnection(int key) {
    int i;
    if (gDwcControl == 0) {
        return 0;
    }
    for (i = 0; i < 0x20; i++) {
        struct Gt2Connection *e = gDwcConnectionSlots[i];
        if (e != 0) {
            if (key == (int)((unsigned char *)Gt2_GetConnectionData(e))[1]) {
                return gDwcConnectionSlots[i];
            }
        }
    }
    return 0;
}
