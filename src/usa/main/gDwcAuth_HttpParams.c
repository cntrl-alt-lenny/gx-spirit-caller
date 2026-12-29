#include "../game/dwc_http.h"

extern char gDwcAuthTestUrl[];

DwcHttpParams gDwcAuth_HttpParams = { gDwcAuthTestUrl, 0, 4096, 0, 0, 0, 20000 };
