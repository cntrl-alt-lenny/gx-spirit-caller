#include "../game/background_load.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"
#include "../game/scene2d.h"

extern char gOv002_FusionMaterialMarkPath[], gOv002_TributeMarkPath[];

void Ov002_MarkTributeOrFusionMaterial(Ov002BoardMarkers *marks, int player, int area, int index,
        int fusion) {
    GraphicsLoadRequest d;

    void *task;
    int copy;
    int i;
    if (marks->markCount == 0) {
        task = File_Load(fusion ? gOv002_FusionMaterialMarkPath : gOv002_TributeMarkPath, 4, 0);
        GraphicsLoad_Init(&d);
        d.flags = (d.flags & ~0xf) | 9;
        d.file = task;
        d.tileOffset = 0xae80;
        d.flags |= 0x10;
        d.paletteOffset = -1;
        GraphicsLoad_Run(&d);
        Memory_Free(task);
    }
    if (fusion) {
        marks->materialNumber = 0;
        marks->markCount = marks->markCount > index + 1 ? marks->markCount : index + 1;
        marks->shownCount = marks->markCount;
        Ov002_GetListCard(index)->raw &= ~0x4000;
        return;
    }
    copy = Ov002_GetCardCopyAt(player, area, index);
    for (i = 0; i < marks->markCount; i++) {
        if (copy == marks->copies[i]) {
            return;
        }
    }
    marks->materialNumber = -1;
    marks->copies[marks->markCount++] = copy;
    marks->shownCount = marks->markCount;
}
