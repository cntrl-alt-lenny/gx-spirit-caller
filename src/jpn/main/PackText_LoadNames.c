#include "../game/file_names.h"

#include "../game/card_data.h"
#include "../game/scene2d.h"

#include <nitro/os_format.h>

extern char gPackIndexPathFormat[], gPackNamesPathFormat[];

void PackText_LoadNames(int language) {
    char paths[0x40];

    PackText_Free();
    if (language < 0) {
        return;
    }
    const char *suffix = gLanguageSuffixes[language];
    OS_SPrintf(paths + 0x20, gPackIndexPathFormat, suffix);
    void *offsets = File_Load(paths + 0x20, 4, 0);
    gCardData.packs->offsets = offsets;
    OS_SPrintf(paths, gPackNamesPathFormat, suffix);
    void *names = File_Load(paths, 4, 0);
    gCardData.packs->names = names;
}
