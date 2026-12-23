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

/* The settings of a wireless scan. */
typedef struct {
    u8 id[8];
    u8 unk_08;
    u8 searching;
    u8 unk_0a[2];
    u16 nickname[10];
} NetworkName;

typedef struct {
    void *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime;
    u8 bssid[6];
    u16 scanType;
    u16 nameLength;
    NetworkName name;
    u16 nameMatchLength;
    u16 unk_36[7];
} ScanParam;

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
    u8 scanBuffer[0x400];
    UsbAp aps[USBAP_MAX];
    UsbApCallback callback;
    ScanParam scan;
    WirelessStatus status;
    u64 scanStart;
    UiTask *task;
    volatile u8 state;          /* the wireless callback sets it too */
    u8 found;
    u8 closed;
    u8 unk_1b87[0x19];
} UsbApSearch;

extern UsbApSearch *data_ov004_02293c40;
#endif
