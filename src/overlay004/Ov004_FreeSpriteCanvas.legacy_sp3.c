#include "ov004_wifi.h"

void Ov004_FreeSpriteCanvas(UiCanvas *canvas) {
    Ov004_FreeTiles(canvas->chars);
    Ov004_ReturnToPool(gOv004_Text->pool, canvas);
}
