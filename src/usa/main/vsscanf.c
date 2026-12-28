typedef struct {
    const char *text;
    int cursor;
} Input;

extern int __StringRead(void *, int, int);
extern int __sformatter(int (*read)(void *, int, int), Input *context, const char *format,
        char *args, int secure);

int vsscanf(const char *src, const char *format, char *args) {
    Input in;

    in.text = src;
    if (src && *src) {
        in.cursor = 0;
        return __sformatter(__StringRead, &in, format, args, 0);
    }
    return -1;
}
