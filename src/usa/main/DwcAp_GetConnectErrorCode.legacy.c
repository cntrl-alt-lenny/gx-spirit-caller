#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

int DwcAp_GetConnectErrorCode(DwcApContext *p)
{
    int result;
    if (p->highestState < 10) {
        if (p->networkResult == 3) {
            result = -51100 - p->networkKind;
        } else if (p->networkResult == 4) {
            result = -51200 - p->networkKind;
        } else {
            result = -51300 - p->networkKind;
        }
    } else if (p->highestState < 13) {
        result = -52000 - p->networkKind;
    } else {
        result = p->checkError;
        if (result == 0) {
            result = -50000 - p->networkKind;
        } else if (result == -1) {
            result = -52100 - p->networkKind;
        } else if (result == -2) {
            result = -52200 - p->networkKind;
        } else if (result == -3) {
            result = -52300 - p->networkKind;
        } else if (result == -4) {
            result = -53000 - p->networkKind;
        } else if (result == -5) {
            result = -53100 - p->networkKind;
        } else if (result == -6) {
            result = -53200 - p->networkKind;
        }
    }
    return result;
}
