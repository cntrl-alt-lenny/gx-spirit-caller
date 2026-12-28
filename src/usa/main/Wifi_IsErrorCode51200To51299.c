int Wifi_IsErrorCode51200To51299(void *unused, int code) {
    if (code >= 51200) {
        if (code <= 51299) {
            return 1;
        }
    }
    return 0;
}
