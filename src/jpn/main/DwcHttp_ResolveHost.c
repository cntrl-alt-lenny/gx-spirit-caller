#include "../game/sockets.h"
#include "../game/dwc_http.h"

/* The host's address, or 0. */
int DwcHttp_ResolveHost(DwcHttp *http) {
    return CPS_Resolve(http->host);
}
