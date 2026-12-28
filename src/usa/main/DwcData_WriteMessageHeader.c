#include <runtime/string.h>

extern char gDwcDataMessageTag[];

/* The header of a message: the size in 4 bytes, the type in 2, then 2 characters of the tag. */
void DwcData_WriteMessageHeader(char *header, int type, int size) {
    strncpy(header + 6, gDwcDataMessageTag, 2);
    *(unsigned short *)(header + 4) = type;
    *(int *)header = size;
}
