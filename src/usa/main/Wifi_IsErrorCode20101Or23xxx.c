/* Test 7 of Wifi_FindErrorText: error code 20101, or 23000 to 23999. */
int Wifi_IsErrorCode20101Or23xxx(int errorType, int errorCode) {
    return errorCode == 20101 || (errorCode >= 23000 && errorCode <= 23999);
}
