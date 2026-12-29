/* DWCi_BACKUPlSetWiFi: copy 14 bytes to gDwcBackupWifiInfo. */

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern char gDwcBackupWifiInfo[];

void DWCi_BACKUPlSetWiFi(const unsigned char *owner) {
    MI_CpuCopyBytes(owner, gDwcBackupWifiInfo, 0xe);
}
