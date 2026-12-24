#include "ov004_wifi.h"

/* Frees a file read with Ov004_LoadFile, and gives its slot back. */
void Ov004_FreeFile(void *file) {
    Ov004_FreeAndClear(&file);
    Ov004_ReturnToPool(gOv004_Files->pool, file);
}
