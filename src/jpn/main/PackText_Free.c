#include "../game/card_data.h"
#include "../game/memory.h"

void PackText_Free(void) {
    if (gCardData.packs->offsets != 0) {
        Task_InvokeLocked(gCardData.packs->offsets);
        gCardData.packs->offsets = 0;
    }
    if (gCardData.packs->names != 0) {
        Task_InvokeLocked(gCardData.packs->names);
        gCardData.packs->names = 0;
    }
    if (gCardData.packs->text != 0) {
        Task_InvokeLocked(gCardData.packs->text);
        gCardData.packs->text = 0;
    }
}
