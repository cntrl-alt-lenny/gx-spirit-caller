#ifndef OV004_SETUP_USBAP_H
#define OV004_SETUP_USBAP_H

/* Search for Nintendo's Wi-Fi USB Connector, which announces itself with an
 * ESSID that starts with "NWCUSBAP". */

#include "ov004_setup_ui.h"

#define USBAP_MAX 16
#define USBAP_MAC_LENGTH 6

typedef struct {
    u8 mac[USBAP_MAC_LENGTH];
    u8 registered;
} UsbAp;

typedef void (*UsbApCallback)(int result);

/* The 32 SSID bytes during the USB connector search. */
typedef struct {
    u8 id[8];
    u8 unk_08;
    u8 searching;
    u8 unk_0a[2];
    u16 displayName[10];
} NetworkName;

typedef struct {
    void *scanMemory;
    u16 scanBufferSize;
    u16 channelMask;
    u16 scanPeriod;
    u8 bssid[6];
    u16 scanType;
    u16 ssidLength;
    NetworkName name;
    u16 unk34;
    u16 pad36[7];        /* Copied with the settings, beyond the scan argument. */
} ScanRequest;

typedef struct {
    u16 state;
    u16 unk_02[0x3df];
} WirelessStatus;

enum {
    USBAP_SEARCHING,
    USBAP_STOPPING,
    USBAP_STOPPED
};

typedef struct {
    u8 library[0xf00];
    u8 scanMemory[0x400];
    UsbAp aps[USBAP_MAX];
    UsbApCallback callback;
    ScanRequest scan;
    WirelessStatus status;
    u64 scanStart;
    UiTask *task;
    volatile u8 state;          /* the wireless callback sets it too */
    u8 found;
    u8 closed;
    u8 unk_1b87[0x19];
} UsbApSearch;

extern UsbApSearch *gOv004_UsbSearch;
#endif
