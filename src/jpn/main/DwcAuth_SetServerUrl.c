#include "../game/dwc_http.h"

void DwcAuth_SetServerUrl(void *p) {
    gDwcAuth_HttpParams.url = p;
}
