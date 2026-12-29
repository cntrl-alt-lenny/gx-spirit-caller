/* DwcLogin_ReleaseWork: end the login part; stop an authentication that still runs. */
#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

extern void DwcAuth_FreeResources(void);
extern void DwcAuth_StopWorker(void);

void DwcLogin_ReleaseWork(void) {
    if (gDwcLogin->authWork != 0) {
        DwcAuth_StopWorker();
        DwcAuth_FreeResources();
        Dwc_FreeMemory(0, gDwcLogin->authWork, 0);
        gDwcLogin->authWork = 0;
    }
    gDwcLogin = 0;
}
