/* DwcData_GetSendSpace: tick func_0204681c(), then clamp func_020624a4()-519 to >=0.
 * legacy_sp3 tier (1.2/sp4). */
extern void *func_0204681c(int key);
extern int func_020624a4(void *);
int DwcData_GetSendSpace(int arg0){
    int r;
    r = func_020624a4(func_0204681c(arg0)) - 519;
    if (r <= 0) r = 0;
    return r;
}
