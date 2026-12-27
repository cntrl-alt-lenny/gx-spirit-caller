/* NNS_FndCreateExpHeapEx: round [start, start + len) inward to 4 bytes; when at least
 * 0x4c bytes remain, hand the range (and arg) to InitExpHeap, else return 0. */
extern void *InitExpHeap(void *self, void *end, int arg);

void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, int arg) {
    unsigned int start = (unsigned int)address;
    unsigned int end = (len + start) & ~3u;
    unsigned int s = (start + 3) & ~3u;
    if (s > end || end - s < 0x4c) {
        return 0;
    }
    return InitExpHeap((void *)s, (void *)end, arg);
}
