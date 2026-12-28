#include <nitro/mi.h>

#include "../game/dwc_match.h"
#include "runtime/intrinsics.h"

extern char gDwcMatchServerCommandMagic[]; /* "SBCM" */
extern char *Gt2_FormatEndpoint(unsigned int address, int port, char *buffer);
extern int GsBrowser_SendServerMessage(struct GsBrowser *browser, char *host, int port,
                                       void *data, int size);

/* Sends a match command to a server of the list, trying up to five times while the send itself
 * gives 2. No answer is waited for. */
int DwcMatch_SendServerCommand(int command, unsigned int address, int port, const int *values,
                               int count) {
    int message[sizeof(DwcServerCommandHeader) / 4 + DWC_MATCH_MAX_PLAYERS]; /* header, values */
    int i;
    int result;

    if (values != 0 && count != 0) {
        Copy32(values, &message[sizeof(DwcServerCommandHeader) / 4], count * sizeof(int));
    } else {
        count = 0;
    }
    __memcpy(message, gDwcMatchServerCommandMagic, 5);
    ((DwcServerCommandHeader *)message)->version = DWC_MATCH_VERSION;
    ((DwcServerCommandHeader *)message)->command = command;
    ((DwcServerCommandHeader *)message)->size = count * sizeof(int);
    ((DwcServerCommandHeader *)message)->port = DWC_MATCH->publicPort;
    ((DwcServerCommandHeader *)message)->address = DWC_MATCH->publicAddress;
    ((DwcServerCommandHeader *)message)->profileId = DWC_MATCH->ownProfileId;
    for (i = 0; i < 5; i++) {
        DwcMatchWork *work = DWC_MATCH;
        char *host = Gt2_FormatEndpoint(address, 0, 0);

        result = GsBrowser_SendServerMessage(
            work->browser, host, port, message,
            ((DwcServerCommandHeader *)message)->size + sizeof(DwcServerCommandHeader));
        if (result == 0) return result;
        if (result != 2) return result;
    }
    return result;
}
