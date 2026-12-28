extern int vsscanf(const char *src, const char *format, char *args);

int sscanf(const char *src, const char *format, ...) {
    unsigned int addr = ((unsigned int)&format & ~3) + sizeof(format);
    char *args = (char *)addr;
    return vsscanf(src, format, args);
}
