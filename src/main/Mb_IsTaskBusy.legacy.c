int Mb_IsTaskBusy(int *p) {
    unsigned t = (unsigned)(p[1] << 31) >> 31;
    if (t != 0u) {
        return 1;
    }
    return 0;
}
