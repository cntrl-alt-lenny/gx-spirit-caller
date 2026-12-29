/* A GsReportErrorCallback. */
#include "../game/dwc_search.h"

void DwcMatch_OnReportError(int error, char *message, void *user) {
    DwcMatch_CheckReportingResult(error);
}
