typedef struct {
    unsigned short first;
    unsigned short last;
} Indices;

int SOCLi_GetWriteBufferFreeSize(void *socket) {
    char *base = *(char **)((char *)socket + 0x68);
    Indices *indices = (Indices *)(base + 0x100);
    int size = *(int *)(base + 0xf8);
    int result = indices->first;

    result = indices->last - result;
    result--;
    if (result < 0) {
        result += size;
    }
    return result;
}
