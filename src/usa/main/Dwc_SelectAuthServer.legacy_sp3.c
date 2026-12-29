#include "../game/network_text.h"

extern void DwcAuth_SetServerUrl(void *p);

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
