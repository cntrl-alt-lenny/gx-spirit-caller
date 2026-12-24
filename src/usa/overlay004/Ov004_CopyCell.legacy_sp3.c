#include "ov004_wifi.h"

/* Copies the entries of a cell. In the file an entry has 6 bytes, without the affine field. */
void Ov004_CopyCell(int display, int cell, UiOam *dst) {
    UiCell *cells = gOv004_Cells[display];
    int count = cells[cell].count;
    char *src = (char *)cells + cells[cell].offset;
    u16 entry[4];
    int i;

    Fill32(0, entry, sizeof(entry));
    for (i = 0; i < count; i++) {
        MIi_CpuCopy16(src, entry, 6);
        Copy32(entry, dst, sizeof(entry));
        src += 6;
        dst++;
    }
}
