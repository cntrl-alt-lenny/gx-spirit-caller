/* The writer that printf gives __pformatter. Returns the stream, or 0 when not all was written. */
struct StandardFile;
extern unsigned int Runtime_WriteStream(char *dst, unsigned int size, unsigned int count,
                                        struct StandardFile *p);

int __FileWrite(void *stream, const char *text, int size) {
    int r = (int)stream;

    if (size != Runtime_WriteStream((char *)text, 1, size, stream)) {
        r = 0;
    }
    return r;
}
