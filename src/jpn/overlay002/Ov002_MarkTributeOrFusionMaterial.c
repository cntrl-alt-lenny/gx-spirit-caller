#include "../game/background_load.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_markers.h"

extern char gOv002_FusionMaterialMarkPath[], gOv002_TributeMarkPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern Ov002CardWord *Ov002_GetListCard(int index);
extern int Ov002_GetCardCopyAt(int player, int area, int index);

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
        Task_Invoke(task);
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
