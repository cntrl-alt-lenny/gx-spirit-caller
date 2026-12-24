#include "ov004_wifi.h"

void Ov004_ClearCanvas(UiCanvas *canvas, int color) {
    canvas->canvas.fill(&canvas->canvas, color);
}
