int Wifi_MatchesErrorText3(int unused, int x) {
    if (x == 0xc79b || (x >= 0xc79c && x <= 0xc79e) || (x >= 0xc7a0 && x <= 0xc7fe) ||
        (x >= 0xc864 && x <= 0xc8c6)) {
        return 1;
    }
    return 0;
}
