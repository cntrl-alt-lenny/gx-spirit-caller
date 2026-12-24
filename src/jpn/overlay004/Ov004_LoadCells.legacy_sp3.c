#include "ov004_wifi.h"

void Ov004_LoadCells(int display, const char *path) {
    u32 size;

    gOv004_Cells[display] = Ov004_LoadFile(path, &size, 4);
}
