int Wifi_IsError31000To31999(int a0, int a1){
    if (a1 >= 0x7918 && a1 <= 0x7cff) return 1;
    return 0;
}
