#include "../game/ov002_duel.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef struct { int index; u32 count; } State;
typedef struct { char pad[0xb88]; int mode; u32 entry; char gap[0xc]; int flag; } Duel;
extern State data_ov002_022d0e4c;
extern Duel gSharedState;

extern u32 data_0210671c[], data_02106724[];
extern char data_ov002_022cd65c[], data_02104c04[];
/* Copy32's assembly body takes source, destination and byte count. */
extern void VBlank_SetCallback(void (*callback)(void));
extern int ScriptPlayer_Finish(void);
extern void Object3d_Finish(void);
extern void MonsterPicture_FreeIndex(void);
extern void CardData_Free(void);
extern void Text_FreeFonts(void);
extern void Memory_FreeGroups(void);
extern int Sound_FadeOut(unsigned int id, int arg);
extern void func_0208e2f4(u16 *ptr, fx32 a, fx32 brightness);
extern void SysWork_AddTime(int x);
extern void Scene_SetFunction(void *arg);
extern int Duel_RunScene(void);
int func_ov002_0229aa5c(void) {
    data_ov002_022d0e4c.count++;
    if (data_ov002_022d0e4c.count < 16) {
        GXx_SetMasterBrightness_((u16 *)0x0400006c, -data_ov002_022d0e4c.count);
        GXx_SetMasterBrightness_((u16 *)0x0400106c, -data_ov002_022d0e4c.count);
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
    Copy32(data_ov002_022cd65c, data_02104c04, 0x22c);
    GX_SetGraphicsMode(1,0,1);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04000014 = 0;
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    *(volatile u32 *)0x04001010 = 0;
    *(volatile u32 *)0x04001014 = 0;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u32 *)0x0400101c = 0;
    Sound_FadeOut(0x08f00001,0);
    Sound_FadeOut(0x08f00000,0);
    func_0208e2f4((volatile u16 *)0x04000050,0x3f,-16);
    func_0208e2f4((volatile u16 *)0x04001050,0x3f,-16);
    GXx_SetMasterBrightness_((u16 *)0x0400006c,0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
    if (gSharedState.mode == 3) {
        u32 entry = gSharedState.entry;
        data_0210671c[entry >> 5] |= 1u << (entry & 31);
        if (gSharedState.flag == 1)
            data_02106724[entry >> 5] |= 1u << (entry & 31);
    }
    if (data_ov002_022cf08c.linked == 0 && data_ov002_022cf08c.duelKind != 3)
        SysWork_AddTime(data_ov002_022cf08c.turnCount << 1);
    Scene_SetFunction(Duel_RunScene);
    return 0;
}
