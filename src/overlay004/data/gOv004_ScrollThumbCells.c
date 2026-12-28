#include "../ov004_wifi.h"

/* Adjacent in the overlay, the WPA tag and empty MAC are independent of the scroll bar. */
const WpaTag gOv004_WpaElementStart = {{0x00, 0x50, 0xf2, 0x01}};
const UiTriple gOv004_ScrollThumbHeights = {{85, 54, 30}};
const UiTriple gOv004_ScrollThumbCells = {{16, 15, 14}};
const UiMacAddress gOv004_NoNetworkMac = {{0, 0, 0, 0, 0, 0}};
