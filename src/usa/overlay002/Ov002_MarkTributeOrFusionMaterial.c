#include "../game/ov002_markers.h"

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
    void *task;
    int f4,f8,fc;
    short f10;
    unsigned short f12,f14,f16;
    int f18;
    char tail[0xc];
} Desc;
extern char gOv002_FusionMaterialMarkPath[], gOv002_TributeMarkPath[];
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void *Ov002_GetListCard(int index);
extern int Ov002_GetCardCopyAt(int player, int area, int index);

void Ov002_MarkTributeOrFusionMaterial(Ov002BoardMarkers *marks, int player, int area, int index,
        int fusion) {
    Desc d;

    void *task;
    int copy;
    int i;
    if (marks->markCount == 0) {
        task = File_Load(fusion ? gOv002_FusionMaterialMarkPath : gOv002_TributeMarkPath, 4, 0);
        GraphicsLoad_Init((Obj *)&d);
        d.f14 = (d.f14 & ~0xf) | 9;
        d.task = task;
        d.fc = 0xae80;
        d.f14 |= 0x10;
        d.f10 = -1;
        GraphicsLoad_Run(&d);
        Task_Invoke(task);
    }
    if (fusion) {
        marks->materialNumber = 0;
        marks->markCount = marks->markCount > index + 1 ? marks->markCount : index + 1;
        marks->shownCount = marks->markCount;
        *(unsigned int *)Ov002_GetListCard(index) &= ~0x4000;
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
