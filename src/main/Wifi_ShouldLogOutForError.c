/* 1 for 3, 4 and 5, which ask for a log-out. */

int Wifi_ShouldLogOutForError(unsigned int x) {
    return (x - 3) <= 2;
}
