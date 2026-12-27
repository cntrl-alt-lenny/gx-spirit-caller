#include "../game/ov002_markers.h"

typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    char pad[0x1c];
    unsigned int a : 8;
    unsigned int b : 8;
} Obj;

extern char data_ov002_022cc21c[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(void *block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_AddChainLinkDisplay(Ov002BoardMarkers *self, int player, int area, int linkNumber) {
    unsigned int buf[10];
    Ov002BoardLocation location;

    void *h;
    int linkCount = self->linkCount;
    if (linkNumber - 1 != linkCount) {
        return;
    }
    location.player = player;
    location.area = area;
    location.index = 0;
    location.faceUp = 0;
    location.battlePosition = 0;
    self->links[self->linkCount++] = location;
    self->linkTimer = 0x10;
    h = File_Load(data_ov002_022cc21c, 4, 0);
    GraphicsLoad_Init((Obj *)buf);
    *(void **)((u8 *)buf + 0) = h;
    *(u16 *)((u8 *)buf + 0x14) = (*(u16 *)((u8 *)buf + 0x14) & ~0xf) | 9;
    *(int *)((u8 *)buf + 0xc) = 0xb980;
    *(short *)((u8 *)buf + 0x10) = -1;
    GraphicsLoad_Run(buf);
    Task_Invoke(h);
    Sound_PlayEffect(0x36, -1, 0, 1);
}
