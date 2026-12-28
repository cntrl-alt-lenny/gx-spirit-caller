#include "../game/dwc_match.h"

extern int Dwc_HasError(void);
struct GsServer;
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);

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
