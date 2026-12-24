#include "ov004_wifi.h"

/* Reads a file and has `load` copy it to the screen's memory. */
void Ov004_LoadGraphics(const char *path, UiLoadFunc load) {
    u32 size;
    void *file;

    file = Ov004_LoadFile(Ov004_GetLanguagePath(path), &size, 4);
    DC_FlushRange(file, size);
    load(file, 0, size);
    Ov004_FreeFile(file);
}
