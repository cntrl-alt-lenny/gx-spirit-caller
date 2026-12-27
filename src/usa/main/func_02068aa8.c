#include <runtime/stdio.h>

extern char data_02101c9c[]; /* "%d" */
extern void GsServer_SetStringField(void *rec, void *name, void *value);

void func_02068aa8(void *p0, void *p1, int value) {
    char rec[20];

    sprintf(rec, data_02101c9c, value);
    GsServer_SetStringField(p0, p1, rec);
}
