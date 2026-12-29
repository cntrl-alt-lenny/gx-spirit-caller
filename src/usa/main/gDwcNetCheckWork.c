#include "../game/dwc_http.h"

int gDwcNetCheck_AcceptsFailures;
DwcHttp *gDwcNetCheckHttp;
DwcNetCheck *gDwcNetCheckWork;
int gDwcNetCheck_IsRedirected;
DwcHttpParams gDwcNetCheckHttpParam;
DwcAuthConfig gDwcNetCheckAuthConfig;
