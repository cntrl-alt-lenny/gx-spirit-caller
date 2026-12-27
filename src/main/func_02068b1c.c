#include <runtime/stdio.h>

extern char data_02101d7c[]; /* "%d" */
extern void GsServer_SetStringField(void *rec, void *name, void *value);

void func_02068b1c(void *p0, void *p1, int value) {
    char rec[20];

    sprintf(rec, data_02101d7c, value);
    GsServer_SetStringField(p0, p1, rec);
}
