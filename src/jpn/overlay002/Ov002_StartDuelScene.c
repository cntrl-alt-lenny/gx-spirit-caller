#include "game/ov002_banner.h"
#include <nitro/mi.h>

typedef unsigned short u16;
typedef int fx32;
typedef struct { char pad[0xd0]; int inputState, inputDelay, music; } State;
typedef struct {
    char pad[0x2c];
    int unk2C;
    char gap[0xb58];
    int mode, entry;
    char gap2[0x2c];
    int firstPortrait, secondPortrait;
} Duel;
typedef struct { int a,b; } SpriteEffect;
typedef struct { SpriteEffect pairs[16]; int last; } SpriteEffects;
extern State data_ov002_022d0e4c;
extern Duel gSharedState;
extern char data_02104c04[], data_ov002_022cd65c[];
extern int data_ov002_022d1a84;
extern char data_ov002_022d1a9c[], data_ov002_022d1a18[], data_ov002_022d0f34[];
extern SpriteEffects data_ov002_022d281c;
extern int data_ov002_022d1320[];
extern char data_ov002_022d1330[], data_ov002_022d1a04[], data_ov002_022d1968[],
        data_ov002_022d19bc[], data_ov002_022d10dc[];
extern void Ov002_InitCardTextView(int *view);
extern void Ov002_InitDuelEffects(void *effects);
extern void Ov002_InitSpriteEffects(SpriteEffects *effects);
extern void Ov002_InitDuelStatus(char *status);
extern int Ov002_LoadSmallCardBack(int cache, int unused1, int unused2, int d);
extern void Ov002_InitDuelBanners(int *banner);
extern void Ov002_InitBoardView(void *self);
extern void Ov002_InitPhaseBar(void *bar);
extern void Ov002_InitCardInfoGraphics(void *p);
extern void Ov002_InitActionMenu(void *self);
extern void Ov002_InitDialogGraphics(void *self);
extern void Ov002_SetCardTextView(int showText);
extern int Puzzle_GetFile(int puzzle);
extern void *File_Load(int path, int alignment, int group);
extern int Ov002_InitPuzzleDuel(void *script);
extern void Task_InvokeLocked(void *block);
extern int func_ov002_021ae978(void);
extern int Ov002_InitDuel(void);
extern void func_0208e2f4(u16 *ptr, fx32 a, fx32 brightness);
extern void Ov002_LoadDuelField(void *self);
extern void Ov002_StartDuelBannerMode(void *banner, int mode, int index);
extern int Ov002_ChooseDuelMusic(void);
extern int Sound_PlayMusic(int music, int flags, int value, int fade);

int Ov002_StartDuelScene(void) {
    void *task;
    Copy32(data_02104c04, data_ov002_022cd65c, 0x22c);
    data_ov002_022d0e4c.inputState = 0;
    data_ov002_022d0e4c.inputDelay = data_ov002_022d0e4c.inputDelay < 4 ? 4 :
            data_ov002_022d0e4c.inputDelay;
    Ov002_InitCardTextView(&data_ov002_022d1a84);
    Ov002_InitDuelEffects(data_ov002_022d1a9c);
    Ov002_InitSpriteEffects(&data_ov002_022d281c);
    Ov002_InitDuelStatus(data_ov002_022d1a18);
    *(int *)(data_ov002_022d1a18 + 0x2c) = gSharedState.firstPortrait;
    *(int *)(data_ov002_022d1a18 + 0x30) = gSharedState.secondPortrait;
    Ov002_LoadSmallCardBack((int)data_ov002_022d0f34, (int)data_ov002_022d1a18,
            gSharedState.secondPortrait, gSharedState.firstPortrait);
    Ov002_InitDuelBanners(data_ov002_022d1320);
    Ov002_InitBoardView(data_ov002_022d1330);
    Ov002_InitPhaseBar(data_ov002_022d1a04);
    Ov002_InitCardInfoGraphics(data_ov002_022d1968);
    Ov002_InitActionMenu(data_ov002_022d19bc);
    Ov002_InitDialogGraphics(data_ov002_022d10dc);
    Ov002_SetCardTextView(0);
    if (gSharedState.mode == 3) {
        task = File_Load(Puzzle_GetFile(gSharedState.entry), 4, 0);
        Ov002_InitPuzzleDuel(task);
        Task_InvokeLocked(task);
    } else if (gSharedState.mode == 2) {
        func_ov002_021ae978();
    } else {
        Ov002_InitDuel();
    }
    func_0208e2f4((volatile u16 *)0x04000050, 0x3f, -16);
    func_0208e2f4((volatile u16 *)0x04001050, 0x3f, -16);
    Ov002_LoadDuelField(data_ov002_022d1330);
    Ov002_StartDuelBannerMode(data_ov002_022d1320, 1, 0);
    data_ov002_022d0e4c.music = Ov002_ChooseDuelMusic();
    Sound_PlayMusic(data_ov002_022d0e4c.music, 1, 0, -1);
    gSharedState.unk2C = 0;
    return 1;
}
