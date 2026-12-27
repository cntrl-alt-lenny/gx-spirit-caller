#include "../game/ov002_markers.h"

typedef unsigned short u16;
typedef struct {
    void *file;
    int unk4, unk8;
    int dest;
    short size;
    u16 unk12;
    u16 kind : 4;
    u16 rest : 12;
    char pad16[6];
    unsigned int a : 8;
    unsigned int b : 8;
    unsigned int : 16;
    int unk20, unk24;
} Obj;
extern char data_ov002_022cc21c[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Obj *load);
extern void Task_Invoke(void *block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_StartResolvingLinkDisplay(Ov002BoardMarkers *self, int linkNumber) {
    Obj obj;

    void *h;
    if (linkNumber != self->linkCount) {
        return;
    }
    (self->linkCount)--;
    self->linkTimer = -0x10;
    h = File_Load(data_ov002_022cc21c, 4, 0);
    GraphicsLoad_Init(&obj);
    obj.kind = 9;
    obj.file = h;
    obj.dest = 0xb980;
    obj.size = -1;
    GraphicsLoad_Run(&obj);
    Task_Invoke(h);
    Sound_PlayEffect(0x36, -1, 0, 1);
}
