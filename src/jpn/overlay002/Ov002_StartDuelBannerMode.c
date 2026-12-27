#include "../game/ov002_view.h"
#include <nitro/os_format.h>

extern int GraphicsLoad_Init(Ov002BannerLoad *load);
extern int GraphicsLoad_Run(Ov002BannerLoad *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_StartRoundBanner(Ov002Banner *banner);
extern void Ov002_StartOpeningBanner(void);
extern void Ov002_StartPhaseBanner(Ov002Banner *banner);
extern void Ov002_StartNextTurnBanner(Ov002Banner *banner);
extern void func_ov002_022a50bc(void);
extern char *data_ov002_022cbd34[];
extern char data_ov002_022cbef8[];
extern char data_ov002_022cbf14[];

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
        func_ov002_022a50bc();
        break;
    case BANNER_PICTURE: {
        char path[32];
        Ov002BannerLoad load;
        void *task;
        if (data_ov002_022d0e4c.cardText != 0) {
            Ov002_SetCardTextView(0);
        }
        OS_SPrintf(path, data_ov002_022cbef8, data_ov002_022cbd34[index]);
        task = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.task = task;
        load.bg = 9;
        load.offset = 0xc980;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        GraphicsLoad_Init(&load);
        load.task = task;
        load.bg = 4;
        load.offset = 0x4780;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(task);
        break;
    }
    case BANNER_LEVEL_UP: {
        Ov002BannerLoad load;
        GraphicsLoad_Init(&load);
        load.task = File_Load(data_ov002_022cbf14, 4, 0);
        load.bg = 9;
        load.offset = 0xb980;
        load.unk10 = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.task);
        Sound_PlayEffect(0x57, -1, 0, 1);
        break;
    }
    }
}
