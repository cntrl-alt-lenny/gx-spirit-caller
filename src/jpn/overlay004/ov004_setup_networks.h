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

extern u16 gOv004_AccessPointScroll;     /* pixels scrolled */

#endif
