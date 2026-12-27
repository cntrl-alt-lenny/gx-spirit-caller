#include "../game/card_data.h"
#include "../game/scene2d.h"

#include <nitro/os_format.h>

extern char *data_020be688[];
extern char data_020c6a3c[], data_020c6a50[];

void PackText_LoadNames(int language) {
    char paths[0x40];

    PackText_Free();
    if (language < 0) {
        return;
    }
    char *suffix = data_020be688[language];
    OS_SPrintf(paths + 0x20, data_020c6a3c, suffix);
    void *offsets = File_Load(paths + 0x20, 4, 0);
    gCardData.packs->offsets = offsets;
    OS_SPrintf(paths, data_020c6a50, suffix);
    void *names = File_Load(paths, 4, 0);
    gCardData.packs->names = names;
}
