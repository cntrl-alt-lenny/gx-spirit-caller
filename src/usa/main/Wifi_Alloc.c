extern void *Memory_AllocForGroup(int size, int alignment, int group);

/* WifiSession.alloc of the game's session. */
void *Wifi_Alloc(int size, int align) {
    return Memory_AllocForGroup(size, align, 3);
}
