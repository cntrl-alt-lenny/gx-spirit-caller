extern void *Task_PostLocked(int size, int alignment, int group);

/* WifiSession.alloc of the game's session. */
void *Wifi_Alloc(int size, int align) {
    return Task_PostLocked(size, align, 3);
}
