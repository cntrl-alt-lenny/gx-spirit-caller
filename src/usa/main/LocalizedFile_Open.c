#include "../game/file_io.h"
#include "../game/save.h"
#include "../game/file_names.h"

#include <nitro/fs.h>

int LocalizedFile_Open(void *file, const char *path) {
    char localPath[32];
    int i = 0;

    if (path[0] != 0) {
        char *dst = localPath;
        unsigned int language = gSave.language;

        do {
            *dst = path[i++];
            if (*dst == '#') {
                *dst = *gLanguageSuffixes[language];
            }
            dst++;
        } while (path[i] != 0);
    }
    localPath[i] = 0;
    return FS_OpenFile(file, localPath);
}
