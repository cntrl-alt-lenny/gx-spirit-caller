#include "../game/ov002_turn.h"
#include "../game/scene2d.h"
#include "../game/background_load.h"
#include "../game/ov002_status.h"
#include <nitro/os_format.h>

extern int File_Exists(const char *path);
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int gOv002_PortraitExpressionLetters[];
extern s8 gOv002_LooksPortraitPathFormat[], gOv002_DuelistPortraitPathFormat[],
        gOv002_FallbackPortraitPath[];

/* Subtract one from bits 5-9, multiply by ten and add bits 0-4 for the picture number. */
#define LOOKS_PICTURE(looks) ((((looks & 0x3e0) >> 5) - 1) * 10 + (looks & 0x1f))

/* Loads a side's portrait with the given expression. Portrait id 0 means a player, drawn from the
 * looks word: gSharedState's for the other side, gSave's for the local one. */
void Ov002_LoadDuelistPortrait(Ov002StatusPanel *self, int side, int expression) {
    s8 path[32];
    GraphicsLoadRequest load;

    void *file;
    self->expressions[side] = expression;
    if (self->visible == 0) {
        return;
    }
    if (self->portraitIds[side] == 0) {
        if (side == (DUEL_INFO.localPlayer ^ 1)) {
            int looks = gSharedState.opponentLooks;
            OS_SPrintf(path, gOv002_LooksPortraitPathFormat, LOOKS_PICTURE(looks),
                    gOv002_PortraitExpressionLetters[expression]);
        } else {
            unsigned int looks = gSave.looks;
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
    load.tileOffset = side == DUEL_INFO.localPlayer ? 0x400 : 0x1400;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}
