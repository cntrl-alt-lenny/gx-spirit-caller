#include "game/ov002_status.h"
#include <nitro/gx_load.h>

enum { MAIN_SPRITES = 4, LINK_WIFI = 2 };       /* MAIN_SPRITES is LAYER_OBJ of scene2d.h */

typedef struct { const char *name; int offset; } Entry;
/* The part of SharedState that is read here. duelType: 0 a single duel, 1 a match. */
typedef struct { char pad0[0xb88]; int duelType, puzzle, unkb90; } DuelSettings;

extern Entry gOv002_DuelStatusPictures[];
extern DuelSettings gSharedState;
extern char gOv002_DuelStatusSpriteSheetPath[];              /* path of a file with 0x100 bytes per picture */
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int GraphicsLoad_Init(Ov002StatusLoad *load);
struct GraphicsFile;
extern void *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern int Link_GetKind(void);

/* The first picture brings the palette. The last of the 11 is for Wi-Fi duels only. Duel types 1
 * and 2 also get one of the pictures of a further file. */
void Ov002_LoadDuelStatusSprites(Ov002StatusPanel *unused) {
    Ov002StatusLoad load;
    int count = 11;
    int i;
    void *file;
    int picture;
    int hasPicture;

    if (Link_GetKind() != LINK_WIFI) {
        count--;
    }
    for (i = 0; i < count; i++) {
        file = File_Load(gOv002_DuelStatusPictures[i].name, 4, 0);
        GraphicsLoad_Init(&load);
        load.flags = (load.flags & ~0xf) | MAIN_SPRITES;
        load.offset = gOv002_DuelStatusPictures[i].offset;
        load.file = file;
        load.unk10 = -(i > 0);      /* palette offset, -1 for no palette */
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    hasPicture = 1;
    if (gSharedState.duelType != 1 && gSharedState.duelType != 2) {
        hasPicture = 0;
    }
    if (hasPicture) {
        file = File_Load(gOv002_DuelStatusSpriteSheetPath, 4, 0);
        if (gSharedState.duelType == 2) {
            picture = 3;
        } else {
            picture = gSharedState.unkb90;
        }
        GX_LoadOBJ((char *)GraphicsFile_GetSpriteTiles(file) + picture * 0x100, 0x3380, 0x100);
        Task_Invoke(file);
    }
}
