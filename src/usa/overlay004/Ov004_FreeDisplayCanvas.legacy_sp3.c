#include "ov004_wifi.h"

void Ov004_FreeDisplayCanvas(int display) {
    Ov004_FreeCanvas(&gOv004_Text->canvases[display]);
}
