#include <nitro/fs.h>

/* Using the shared, writable gSave here changes the language lookup code. */
struct Settings {
    unsigned int pad;
    unsigned int language : 3;
    unsigned int rest : 29;
};
extern const struct Settings gSave;
extern const char *gLanguageSuffixes[];

int LocalizedFile_Open(void *file, const char *path) {
    char localPath[32];
    int i = 0;

    if (path[0] != 0) {
        char *dst = localPath;

        do {
            *dst = path[i++];
            if (*dst == '#') {
                *dst = *gLanguageSuffixes[gSave.language];
            }
            dst++;
        } while (path[i] != 0);
    }
    localPath[i] = 0;
    return FS_OpenFile(file, localPath);
}
