int Wifi_IsErrorForText4(int unused, int x) {
    if ((x >= 0xcb20 && x <= 0xcb23) || (x >= 0xcb84 && x <= 0xcb87) || (x >= 0xcbe8 && x <= 0xcbeb)) {
        return 1;
    }
    return 0;
}
