int Wifi_IsError31000To31999(int unused, int errorCode) {
    if (errorCode >= 31000 && errorCode <= 31999) {
        return 1;
    }
    return 0;
}
