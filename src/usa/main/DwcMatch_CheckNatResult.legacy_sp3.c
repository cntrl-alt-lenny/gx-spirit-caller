#include "../game/dwc_status.h"
#include "../game/dwc_search.h"
#include "../game/dwc_session.h"

int DwcMatch_CheckNatResult(int code) {
    int kind;
    int sub;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = 9;
        sub = -1;
        break;
    case 2:
        kind = DWC_ERROR_NETWORK;
        sub = -50;
        break;
    case 3:
        kind = DWC_ERROR_NETWORK;
        sub = -30;
        break;
    }
    DwcMatch_Fail(kind, (sub - 86000));
    return code;
}
