/* DwcData_GetSendSpace: tick func_02046888(), then clamp func_02062518()-519 to >=0.
 * legacy_sp3 tier (1.2/sp4). */
extern void *func_02046888(int key);
extern int func_02062518(void *);
int DwcData_GetSendSpace(int arg0){
    int r;
    r = func_02062518(func_02046888(arg0)) - 519;
    if (r <= 0) r = 0;
    return r;
}
