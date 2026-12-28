int Wifi_IsErrorCode51200To51299(void *arg0, int arg1) {
    if (arg1 >= 0xc800) {
        if (arg1 <= 0xc863) {
            return 1;
        }
    }
    return 0;
}
