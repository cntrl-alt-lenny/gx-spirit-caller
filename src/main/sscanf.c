extern int vsscanf(int src, int format, void *args);

int sscanf(int src, int format, ...) {
    unsigned int addr = ((unsigned int)&format & ~3) + sizeof(format);
    void *args = (void *)addr;
    return vsscanf(src, format, args);
}
