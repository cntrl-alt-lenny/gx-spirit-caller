#include "../game/dwc_http.h"

extern unsigned int CPS_Resolve(char *str);

/* The host's address, or 0. */
int DwcHttp_ResolveHost(DwcHttp *http) {
    return CPS_Resolve(http->host);
}
