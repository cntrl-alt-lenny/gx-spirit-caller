#include "../game/ov002_markers.h"
#include "game/ov002_status.h"

enum { SUB_SPRITES = 9 };           /* LAYER_DB_OBJ of scene2d.h */

extern char gOv002_ChainLinkGraphicsPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern void Task_Invoke(void *block);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

/* Takes the last link off the display, with its picture and sound. Any other link is ignored. */
void Ov002_StartResolvingLinkDisplay(Ov002BoardMarkers *self, int linkNumber) {
    Ov002StatusLoad load;
    void *file;

    if (linkNumber != self->linkCount) {
        return;
    }
    self->linkCount--;
    self->linkTimer = -LINK_TICKS;
    file = File_Load(gOv002_ChainLinkGraphicsPath, 4, 0);
    GraphicsLoad_Init(&load);
    load.flags = (load.flags & ~0xf) | SUB_SPRITES;
    load.file = file;
    load.offset = 0xb980;
    load.unk10 = -1;                /* no palette */
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    Sound_PlayEffect(0x36, -1, 0, 1);
}
