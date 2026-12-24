#include <nitro/fs.h>

struct Settings { unsigned int pad; unsigned int language:3; unsigned int rest:29; };
extern const struct Settings gSave;
extern const char *data_020be77c[];

int LocalizedFile_Open(void *obj, const char *src) {
    char buf[32];
    int i = 0;
    if (src[0] != 0) {
        char *dst = buf;
        do {
            *dst = src[i++];
            if (*dst == '#')
                *dst = *data_020be77c[gSave.language];
            dst++;
        } while (src[i] != 0);
    }
    buf[i] = 0;
    return FS_OpenFile(obj, buf);
}
