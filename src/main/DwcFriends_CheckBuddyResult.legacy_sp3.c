extern void DwcFriends_FailUpdate(int type, int code);

int DwcFriends_CheckBuddyResult(int result) {
    int type;
    int code;
    if (result == 0) return 0;
    switch (result) {
    case 1:
        type = 9;
        code = -1;
        break;
    case 2:
        type = 9;
        code = -2;
        break;
    case 3:
        type = 6;
        code = -10;
        break;
    case 4:
        type = 6;
        code = -20;
        break;
    }
    /* Results above 4 leave type and code unset, as in the original. */
    DwcFriends_FailUpdate(type, code - 71000);
    return result;
}
