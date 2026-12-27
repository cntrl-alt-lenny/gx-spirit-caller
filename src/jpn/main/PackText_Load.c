#include "../game/card_data.h"
#include "../game/scene2d.h"

#include <nitro/os_format.h>

extern char *data_020be688[];
extern char data_020c6a3c[], data_020c6a50[];
extern char data_020c6a64[];

void PackText_Load(int language) {
    char indexPath[0x20];
    char namesPath[0x20];
    char textPath[0x20];
    char *suffix;

    PackText_Free();
    if (language < 0) {
        return;
    }
    suffix = data_020be688[language];
    OS_SPrintf(indexPath, data_020c6a3c, suffix);
    gCardData.packs->offsets = File_Load(indexPath, 4, 0);
    OS_SPrintf(namesPath, data_020c6a50, suffix);
    gCardData.packs->names = File_Load(namesPath, 4, 0);
    OS_SPrintf(textPath, data_020c6a64, suffix);
    gCardData.packs->text = File_Load(textPath, 4, 0);
}
