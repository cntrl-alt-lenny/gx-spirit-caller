/* The second byte of the connection data identifies the player. */

#include "../game/dwc_connections.h"

struct Gt2Connection;
extern struct Gt2Connection *gDwcConnectionSlots[32];

int Dwc_HasPlayerConnection(int key) {
    int i;
    for (i = 0; i < 0x20; i++) {
        struct Gt2Connection *e = gDwcConnectionSlots[i];
        if (e != 0) {
            if (key == (int)((unsigned char *)Gt2_GetConnectionData(e))[1]) return 1;
        }
    }
    return 0;
}
