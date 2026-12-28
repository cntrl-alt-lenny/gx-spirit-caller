#include "../game/file_names.h"

#include "../game/card_data.h"
#include "../game/scene2d.h"

#include <nitro/os_format.h>

extern char gPackIndexPathFormat[], gPackNamesPathFormat[];
extern char gPackTextPathFormat[];

void PackText_Load(int language) {
    char indexPath[0x20];
    char namesPath[0x20];
    char textPath[0x20];
    const char *suffix;

    PackText_Free();
    if (language < 0) {
        return;
    }
    suffix = gLanguageSuffixes[language];
    OS_SPrintf(indexPath, gPackIndexPathFormat, suffix);
    gCardData.packs->offsets = File_Load(indexPath, 4, 0);
    OS_SPrintf(namesPath, gPackNamesPathFormat, suffix);
    gCardData.packs->names = File_Load(namesPath, 4, 0);
    OS_SPrintf(textPath, gPackTextPathFormat, suffix);
    gCardData.packs->text = File_Load(textPath, 4, 0);
}
