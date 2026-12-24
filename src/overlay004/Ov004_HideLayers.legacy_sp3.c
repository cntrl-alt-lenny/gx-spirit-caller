#include "ov004_wifi.h"

void Ov004_HideLayers(int display, int planes) {
    if (display == UI_TOP) {
        SetTopLayers(GetTopLayers() & ~planes);
    } else {
        SetBottomLayers(GetBottomLayers() & ~planes);
    }
}
