#ifndef GAME_WCM_RECORDS_H
#define GAME_WCM_RECORDS_H

/* What WCM_StartupAsync is given. */
typedef struct WcmConfig {
    unsigned int dmaNo;             /* the low two bits count (guess) */
    void *apListBuffer;             /* WcmConfigure aligns it; null with size 0 for no list */
    unsigned int apListSize;        /* WcmConfigure keeps what is left after the aligning */
    unsigned int apListMode;
} WcmConfig;

/* What a scan tells about a network: WcmWork.bssDesc and WcmApEntry.bssDesc. */
typedef struct WcmBssDesc {
    unsigned short length;            /* 0x00: of the whole, in halfwords (WM_StartConnectEx) */
    unsigned short info;
    union { unsigned char bssid[6], address[6]; };           /* 0x04 */
    union { unsigned short ssidLength, nameBytes; };        /* 0x0a */
    union { unsigned char ssid[0x20], name[0x20]; };         /* 0x0c */
    unsigned short flags;
    union { unsigned short basicRates, markedRates; };        /* 0x2e (guess) */
    union { unsigned short supportedRates, rateMask; };    /* 0x30 (guess) */
    unsigned short beaconInterval;
    unsigned short unk34;
    unsigned short channel;
    unsigned char pad38[4];
    unsigned short gameInfoLength;    /* 0x3c: not 0: another console, no access point */
    unsigned char pad3e[0x82];
} WcmBssDesc;                         /* 0xc0 bytes */

typedef struct WepOptions {
    unsigned char mode; /* 0 uses no key */
    unsigned char keyId;
    unsigned char key[0x50];
} WepOptions;

int WCM_StartupAsync(const WcmConfig *config, void (*notify)(void *event));

#endif
