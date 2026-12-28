/* DWCi_BACKUPlSetWiFi: copy 14 bytes to gDwcBackupWifiInfo. */

extern void func_02094688(const void *src, void *dst, unsigned int size);
extern char gDwcBackupWifiInfo[];

void DWCi_BACKUPlSetWiFi(const unsigned char *owner) {
    func_02094688(owner, gDwcBackupWifiInfo, 0xe);
}
