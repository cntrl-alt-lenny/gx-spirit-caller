#include "../game/ov002_duel.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef struct { int index; u32 fadeStep; } State;
typedef struct { char pad[0xb88]; int mode; u32 entry; char gap[0xc]; int result; } Duel;
extern State gOv002_DuelScene;
extern Duel gSharedState;

extern u32 gSave_PuzzlesPlayed[], gSave_PuzzlesSolved[];
extern char gOv002_DuelInfo[], gSharedState_DuelInfo[];

extern void VBlank_SetCallback(void (*callback)(void));
extern int ScriptPlayer_Finish(void);
extern void Object3d_Finish(void);
extern void MonsterPicture_FreeIndex(void);
extern void CardData_Free(void);
extern void Text_FreeFonts(void);
extern void Memory_FreeGroups(void);
extern int Sound_FadeOut(unsigned int id, int frames);
extern void G2x_SetPlaneBrightness(volatile u16 *ptr, fx32 a, fx32 brightness);
extern void SysWork_AddTime(int ticks);
typedef int (*SceneStep)(void);
extern void Scene_SetFunction(SceneStep scene);
extern int Duel_RunScene(void);

int Ov002_FinishDuelScene(void) {
    gOv002_DuelScene.fadeStep++;
    if (gOv002_DuelScene.fadeStep < 16) {
        GXx_SetMasterBrightness_((u16 *)0x0400006c, -gOv002_DuelScene.fadeStep);
        GXx_SetMasterBrightness_((u16 *)0x0400106c, -gOv002_DuelScene.fadeStep);
        return 0;
    }
    *(volatile u32 *)0x04000000 &= ~0xe000;
    *(volatile u32 *)0x04001000 &= ~0xe000;
    *(volatile u32 *)0x04000000 &= ~0x1f00;
    *(volatile u32 *)0x04001000 &= ~0x1f00;
    VBlank_SetCallback(0);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    ScriptPlayer_Finish();
    Object3d_Finish();
    MonsterPicture_FreeIndex();
    CardData_Free();
    Text_FreeFonts();
    Memory_FreeGroups();
    Copy32(gOv002_DuelInfo, gSharedState_DuelInfo, 0x22c);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    Sound_FadeOut(0x08f00001, 0);
    Sound_FadeOut(0x08f00000, 0);
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    GXx_SetMasterBrightness_((u16 *)0x0400006c, 0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c, 0);
    if (gSharedState.mode == 3) {
        u32 entry = gSharedState.entry;
        gSave_PuzzlesPlayed[entry >> 5] |= 1u << (entry & 31);
        if (gSharedState.result == 1) {
            gSave_PuzzlesSolved[entry >> 5] |= 1u << (entry & 31);
        }
    }
    if (gOv002_Duel.linked == 0 && gOv002_Duel.duelKind != 3) {
        SysWork_AddTime(gOv002_Duel.turnCount << 1);
    }
    Scene_SetFunction(Duel_RunScene);
    return 0;
}
