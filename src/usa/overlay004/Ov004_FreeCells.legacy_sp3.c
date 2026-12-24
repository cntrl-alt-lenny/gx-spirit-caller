#include "ov004_wifi.h"

void Ov004_FreeCells(int display) {
    Ov004_FreeFile(gOv004_Cells[display]);
    gOv004_Cells[display] = 0;
}
