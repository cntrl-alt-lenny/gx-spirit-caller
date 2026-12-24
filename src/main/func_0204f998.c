/* func_0204f998: if DwcMatch_GetWork() is null return 0; set a0->f0 = it + 0x2d0;
 * return its f13 byte + 1. (Re-calls the accessor each use.) */
extern unsigned char *DwcMatch_GetWork(void);
int func_0204f998(int *a0){
    if (!DwcMatch_GetWork()) return 0;
    *a0 = (int)(DwcMatch_GetWork() + 0x2d0);
    return DwcMatch_GetWork()[13] + 1;
}
