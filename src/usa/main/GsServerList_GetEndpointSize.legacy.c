int GsServerList_GetEndpointSize(int entryFlags) {
    int size = 5;

    if (entryFlags & 0x2) {
        size += 4;
    }
    if (entryFlags & 0x8) {
        size += 4;
    }
    if (entryFlags & 0x10) {
        size += 2;
    }
    if (entryFlags & 0x20) {
        size += 2;
    }
    return size;
}
