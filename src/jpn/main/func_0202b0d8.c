#include <nitro/fs.h>

struct Settings { unsigned int pad; unsigned int language:3; unsigned int rest:29; };
extern const struct Settings data_02104e6c;
extern const char *data_020be688[];

int func_0202b0d8(void *obj, const char *src) {
    char buf[32];
    int i = 0;
    if (src[0] != 0) {
        char *dst = buf;
        do {
            *dst = src[i++];
            if (*dst == '#')
                *dst = *data_020be688[data_02104e6c.language];
            dst++;
        } while (src[i] != 0);
    }
    buf[i] = 0;
    return FS_OpenFile(obj, buf);
}
