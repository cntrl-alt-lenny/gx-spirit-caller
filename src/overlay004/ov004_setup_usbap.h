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

typedef struct {
    u8 library[0xf00];
    u8 scanBuffer[0x400];
    UsbAp aps[USBAP_MAX];
    UsbApCallback callback;
    u8 scanParam[0x804];
    u64 scanStart;
    UiTask *task;
    u8 state;
    u8 found;
    u8 closed;
} UsbApSearch;

extern UsbApSearch *data_ov004_02293c40;
#endif
