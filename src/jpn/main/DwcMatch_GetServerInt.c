#include "../game/dwc_status.h"
#include "../game/server_browser.h"
#include "../game/dwc_match.h"

struct GsServer;

/* An integer key of the server at `index` of the list, or `fallback`. */
int DwcMatch_GetServerInt(int index, const unsigned char *name, int fallback) {
    if (DWC_MATCH == 0 || Dwc_HasError() != 0) {
        return fallback;
    }
    {
        DwcMatchWork *work = DWC_MATCH;
        struct GsServer *server = GsBrowser_GetServer(work->browser, index);

        if (server != 0) {
            fallback = GsServer_GetIntField(server, name, fallback);
        }
    }
    return fallback;
}
