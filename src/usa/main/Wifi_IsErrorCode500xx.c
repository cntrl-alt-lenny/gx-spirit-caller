/* Test 6 of Wifi_FindErrorText: error codes 50000 to 50099, whatever the type. */
int Wifi_IsErrorCode500xx(int errorType, int errorCode) {
    if (errorCode >= 50000 && errorCode <= 50099) {
        return 1;
    }
    return 0;
}
