/* Wifi_EnsureUserRecord — branch dispatch wrapper, returns 0/1 */

#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

struct DwcUserData;

int Wifi_EnsureUserRecord(struct DwcUserData *a, int gameCode)
{
    if (DWC_CheckUserData(a)) {
        Dwc_InspectLoginIds(a);
        return 0;
    }
    Dwc_CreateUserRecord(a, gameCode);
    Dwc_ClearUserDataDirtyFlag(a);
    Dwc_InspectLoginIds(a);
    return 1;
}
