#ifndef GAME_DWC_BACKUP_WIFI_H_
#define GAME_DWC_BACKUP_WIFI_H_

/* Labels within the 14 packed bytes copied to the backup page. */
extern unsigned char gDwcBackupWifiInfo[];
extern unsigned char gDwcBackupWifiInfo_PackedTempUserId[];
extern unsigned char gDwcBackupWifiInfo_PackedTempUserIdBits5To36[];
extern unsigned char gDwcBackupWifiInfo_PackedPassword[];
extern unsigned char gDwcBackupWifiInfo_TempUserIdSeed[];

/* A saved page ends with its owner and a checksum; the buffer goes on with the
 * page read back for comparison and the checksum table. */
typedef struct DwcBackupPage {
    unsigned char data[0xf0];
    unsigned char owner[14];
    unsigned short crc;
    unsigned char check[0x100];
    unsigned short table[0x100];
} DwcBackupPage;

struct DwcConsoleId;
extern int DWCi_BM_SetWiFiInfo(struct DwcConsoleId *info, struct DwcBackupPage *page);

#endif
