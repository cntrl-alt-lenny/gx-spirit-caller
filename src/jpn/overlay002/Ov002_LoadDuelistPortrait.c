#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/os_format.h>

extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern int File_Exists(void *path);
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int gOv002_DuelInfo[];
extern char gSharedState[], gSave[];
extern s8 *gOv002_PortraitExpressionLetters[];
extern s8 gOv002_LooksPortraitPathFormat[], gOv002_DuelistPortraitPathFormat[], gOv002_FallbackPortraitPath[];

#define LOCAL_PLAYER gOv002_DuelInfo[1]
/* The picture number for a player's looks word: ten for each step of bits 5-9, plus bits 0-4. */
#define LOOKS_PICTURE(looks) ((((looks & 0x3e0) >> 5) - 1) * 10 + (looks & 0x1f))

/* Loads a side's portrait with the given expression. Portrait id 0 means a player, drawn from the
 * looks word: gSharedState's for the other side, gSave's for the local one. */
void Ov002_LoadDuelistPortrait(Ov002StatusPanel *self, int side, int expression) {
    s8 path[32];
    Ov002StatusLoad load;

    void *file;
    self->expressions[side] = expression;
    if (self->visible == 0) {
        return;
    }
    if (self->portraitIds[side] == 0) {
        if (side == (LOCAL_PLAYER ^ 1)) {
            int looks = *(int *)(gSharedState + 0xba8);
            OS_SPrintf(path, gOv002_LooksPortraitPathFormat, LOOKS_PICTURE(looks),
                    gOv002_PortraitExpressionLetters[expression]);
        } else {
            unsigned int looks = *(unsigned int *)(gSave + 0xa64);
            OS_SPrintf(path, gOv002_LooksPortraitPathFormat, LOOKS_PICTURE(looks),
                    gOv002_PortraitExpressionLetters[expression]);
        }
    } else {
        OS_SPrintf(path, gOv002_DuelistPortraitPathFormat, self->portraitIds[side],
                gOv002_PortraitExpressionLetters[expression]);
    }
    if (File_Exists(path) == 0) {
        OS_SPrintf(path, gOv002_FallbackPortraitPath);
    }
    file = File_Load((const char *)path, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.flags = (load.flags & ~0xf) | 4;
    load.offset = side == LOCAL_PLAYER ? 0x400 : 0x1400;
    load.unk10 = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}
