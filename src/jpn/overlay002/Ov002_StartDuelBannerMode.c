#include "../game/ov002_view.h"
#include "../game/scene2d.h"

extern void Ov002_SetCardTextView(int showText);
extern void Ov002_StartRoundBanner(Ov002Banner *banner);
extern void Ov002_StartOpeningBanner(void);
extern void Ov002_StartPhaseBanner(Ov002Banner *banner);
extern void Ov002_StartNextTurnBanner(Ov002Banner *banner);
/* Hides the duel status. */
extern void Ov002_HideDuelStatus(void);
extern char *gOv002_BannerPictureNames[];     /* names of the banner pictures */
extern char gOv002_BannerPicturePathFormat[];      /* path format that takes such a name */
extern char gOv002_LevelUpBannerPath[];      /* path of the level-up graphics */

/* Starts a banner from its first step. index is the picture for BANNER_PICTURE, the phase for
 * BANNER_PHASE and the player for BANNER_NEXT_TURN. */
void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index) {
    banner->mode = mode;
    banner->index = index;
    banner->step = 0;
    banner->timer = 0;
    switch (mode) {
    case BANNER_ROUND:
        Ov002_StartRoundBanner(banner);
        break;
    case BANNER_OPENING:
        Ov002_StartOpeningBanner();
        break;
    case BANNER_PHASE:
        Ov002_StartPhaseBanner(banner);
        break;
    case BANNER_NEXT_TURN:
        Ov002_StartNextTurnBanner(banner);
        break;
    case BANNER_SURRENDER:
    case BANNER_TIME_0:
    case BANNER_TIME_1:
    case BANNER_TIME_2:
        Ov002_HideDuelStatus();
        break;
    case BANNER_PICTURE: {
        char path[32];
        GraphicsLoadRequest load;
        void *task;
        if (gOv002_DuelScene.cardText != 0) {
            Ov002_SetCardTextView(0);
        }
        OS_SPrintf(path, gOv002_BannerPicturePathFormat, gOv002_BannerPictureNames[index]);
        task = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.file = task;
        load.layer = LAYER_DB_OBJ;
        load.tileOffset = 0xc980;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        GraphicsLoad_Init(&load);
        load.file = task;
        load.layer = LAYER_OBJ;
        load.tileOffset = 0x4780;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(task);
        break;
    }
    case BANNER_LEVEL_UP: {
        GraphicsLoadRequest load;
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv002_LevelUpBannerPath, 4, 0);
        load.layer = LAYER_DB_OBJ;
        load.tileOffset = 0xb980;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
        Sound_PlayEffect(0x57, -1, 0, 1);
        break;
    }
    }
}
