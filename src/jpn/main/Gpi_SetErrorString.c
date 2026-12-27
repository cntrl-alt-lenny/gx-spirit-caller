extern void Gpi_CopyString(char *dst, char *src, int capacity);

void Gpi_SetErrorString(void *context, char *message) {
    Gpi_CopyString(*(char **)context, message, 0x100);
}
