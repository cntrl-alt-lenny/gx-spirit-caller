/* Wifi_IsErrorCode20108: returns `r1 == 0x4e8c`. (Note: r0 unused; arg in r1.) */

int Wifi_IsErrorCode20108(int unused, int x) {
    return x == 0x4e8c;
}
