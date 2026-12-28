#include "../game/dwc_http.h"

/* The connection check's error code. */
int DwcNetCheck_GetResultCode(void) {
    return gDwcNetCheckWork->errorCode;
}
