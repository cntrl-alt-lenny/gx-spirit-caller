#include "../game/dwc_http_data.h"
#include "../game/dwc_http.h"

void DwcHttp_FreeResponseFields(DwcHttp *http, DwcHttpField *entry, int count) {
    DwcHttpFreeFunc freeFunc = http->params.free;
    int i;

    for (i = 0; i < count; i++) {
        if (entry[i].label != 0) {
            freeFunc(gDwcHttpFreeResponseLabelTag, entry[i].label, 0);
            entry[i].label = 0;
        }
        if (entry[i].value != 0) {
            freeFunc(gDwcHttpFreeEntryValueTag, entry[i].value, 0);
            entry[i].value = 0;
        }
    }
}
