extern char *data_021a8d2c;

void WMi_SetCallbackTable(int index, int callback) {
    int *p = (int *)(data_021a8d2c + index * 4);
    *(int *)((char *)p + 0x18) = callback;
}
