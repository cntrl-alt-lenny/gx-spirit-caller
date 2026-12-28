/* DwcData_ClearWorkPointer: zero-out leaf — *(int *)gDwcDataWork = 0. */

extern char gDwcDataWork[];

void DwcData_ClearWorkPointer(void) {
    *(int *)gDwcDataWork = 0;
}
