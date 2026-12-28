/* DwcAp_IsUsbAccessPoint: return !memcmp(a0, gDwcApUsbAccessPointName, 8). legacy_sp3 tier (1.2/sp4). */
extern char gDwcApUsbAccessPointName[];
extern int memcmp(int left, void *right, int count);
int DwcAp_IsUsbAccessPoint(int a0){
    return memcmp(a0, gDwcApUsbAccessPointName, 8) == 0;
}
