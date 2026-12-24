#include "ov004_wifi.h"

void Ov004_ShowLayers(int display, int planes) {
    if (display == UI_TOP) {
        SetTopLayers(GetTopLayers() | planes);
    } else {
        SetBottomLayers(GetBottomLayers() | planes);
    }
}
