extern char *data_021a8c4c;

void WMi_SetCallbackTable(int index, int callback) {
    int *p = (int *)(data_021a8c4c + index * 4);
    *(int *)((char *)p + 0x18) = callback;
}
