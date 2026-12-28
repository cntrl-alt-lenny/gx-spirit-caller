/* DwcAp_IsUsbAccessPoint: return !memcmp(a0, gDwcApUsbAccessPointName, 8). legacy_sp3 tier (1.2/sp4). */
extern char gDwcApUsbAccessPointName[];
extern int memcmp(const void *left, const void *right, unsigned int count);
int DwcAp_IsUsbAccessPoint(unsigned char *a0){
    return memcmp(a0, gDwcApUsbAccessPointName, 8) == 0;
}
