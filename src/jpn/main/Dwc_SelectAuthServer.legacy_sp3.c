#include "../game/dwc_http.h"
#include "../game/dwc_status.h"
#include "../game/network_text.h"

void Dwc_SelectAuthServer(int sel) {
    switch (sel) {
    case 0:
        DwcAuth_SetServerUrl(gDwcAuthTestServerUrl);
        break;
    case 1:
        DwcAuth_SetServerUrl(gDwcAuthDevServerUrl);
        break;
    case 2:
        DwcAuth_SetServerUrl(gDwcReleaseServerUrl);
        break;
    }
}
