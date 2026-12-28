/* DwcMatch_SetWork: write u32 at gDwcMatchWork+0x0. */

extern char gDwcMatchWork[];

void DwcMatch_SetWork(void *p) {
    *(void **)gDwcMatchWork = p;
}
