int Script_ReleaseSharedObject(int *p) {
    if (*p == 0) {
        return 0;
    }
    *p = 0;
    return 1;
}
