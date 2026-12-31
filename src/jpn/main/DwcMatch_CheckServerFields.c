#include "../game/dwc_search.h"
#include "../game/network_text.h"

/* Return the field under gDwcMatchPidKey, or zero if a required field is missing.
 * The second reservation lookup uses zero as the fallback. */

struct GsServer;
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);

int DwcMatch_CheckServerFields(void *self) {
    if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchNumPlayersKey, -1) == -1) {
        return 0;
    }
    if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchMaxPlayersKey, -1) == -1) {
        return 0;
    }
    if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchTypeKey, -1) == -1) {
        return 0;
    }
    if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchReservationKey, -1) == -1) {
        if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchReservationKey, 0) == 0) {
            return 0;
        }
    }
    if (GsServer_GetIntField(self, (unsigned char *)gDwcMatchVersionKey, -1) == -1) {
        return 0;
    }
    return GsServer_GetIntField(self, (unsigned char *)gDwcMatchPidKey, 0);
}
