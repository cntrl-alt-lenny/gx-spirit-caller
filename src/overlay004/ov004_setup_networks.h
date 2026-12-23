#ifndef OV004_SETUP_NETWORKS_H
#define OV004_SETUP_NETWORKS_H

/* The screen that lists the wireless networks found, and the search. */

#include "ov004_setup_ui.h"

#define NETWORK_MAX 20
#define NETWORK_SSID_LENGTH 32
#define NETWORK_MAC_LENGTH 6

#define NETWORK_ROWS 5
#define NETWORK_ROW_HEIGHT 28
#define SECURITY_KINDS 3
#define SIGNAL_LEVELS 4

typedef struct {
    u8 ssid[NETWORK_SSID_LENGTH];
    u8 mac[NETWORK_MAC_LENGTH];
    u16 signal;
    u8 security;
} FoundNetwork;

/* The work area of the search. */
typedef struct {
    u8 library[0xf00];
    u8 scanBuffer[0x400];
    FoundNetwork networks[NETWORK_MAX];
} NetworkSearch;

extern NetworkSearch *data_ov004_02293c2c;

typedef struct {
    FoundNetwork *networks;
    void *map;
    void *palette;
    u32 reserved0c;
    UiOam *security[NETWORK_ROWS];
    UiOam *signal[NETWORK_ROWS];
    UiTask *scrollTask;
    u32 reserved3c;
    u16 scrollEnd;
    u16 securityChars[SECURITY_KINDS];
    u16 signalChars[SIGNAL_LEVELS];
    u8 reserved50;
    u8 count;
    u8 chosen;
    u8 reserved53;
    u8 outcome;
    u8 reserved55;
    u8 scrolled;                /* the rows have moved, their background not yet */
    u8 reserved57;
    u8 barRefused;
    u8 refused;
} NetworkList;

extern NetworkList *data_ov004_02293bb4;
extern u16 data_ov004_02293bb0;     /* pixels scrolled */

#endif
