/* NNS_FndCreateFrmHeapEx: round [start, start + len) inward to 4 bytes; when at least
 * 0x30 bytes remain, hand the range (and arg) to InitFrameHeap, else return 0. */
extern void *InitFrameHeap(void *heap, void *end, unsigned short flags);

void *NNS_FndCreateFrmHeapEx(unsigned int start, unsigned int len, unsigned short arg) {
    unsigned int end = (len + start) & ~3u;
    unsigned int s = (start + 3) & ~3u;
    if (s > end || end - s < 0x30) {
        return 0;
    }
    return InitFrameHeap((void *)s, (void *)end, arg);
}
