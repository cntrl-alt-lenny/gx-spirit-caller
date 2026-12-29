#ifndef GAME_SCRIPT_LISTS_H_
#define GAME_SCRIPT_LISTS_H_

#include "../game/script_player.h"

/* Script_CreateObjects reads command pointers and kinds between the two marker words. */
#define SCRIPT_LIST(count) \
    typedef union { \
        struct { \
            u32 begin; \
            ScriptPart parts[count]; \
            u32 end; \
        } data; \
        u32 words[2 + 2 * (count)]; \
    } ScriptList##count

SCRIPT_LIST(1);
SCRIPT_LIST(2);
SCRIPT_LIST(3);
SCRIPT_LIST(4);
SCRIPT_LIST(5);
SCRIPT_LIST(6);
SCRIPT_LIST(8);
SCRIPT_LIST(10);
SCRIPT_LIST(12);
SCRIPT_LIST(20);
SCRIPT_LIST(25);
SCRIPT_LIST(34);
SCRIPT_LIST(35);
SCRIPT_LIST(36);
SCRIPT_LIST(67);
SCRIPT_LIST(108);
SCRIPT_LIST(126);
#undef SCRIPT_LIST

extern ScriptList1 gAttackReflectionScript;
extern ScriptList4 gBattleCutInScript;
extern ScriptList20 gBattleSupportsScript;
extern ScriptList3 gCardInfoPictureScript;
extern ScriptList3 gDisplayCardScript;
extern ScriptList12 gDuelEffectSubScript;
extern ScriptList67 gDuelEffectsMainScript;
extern ScriptList4 gKeypadSceneScript;
extern ScriptList8 gModelViewScript;
extern ScriptList6 gMonsterViewScript;
extern ScriptList3 gOv006_CardInfoScript;
extern ScriptList108 gListPageScript;
extern ScriptList34 gPackPageListScript;
extern ScriptList36 gPopupScript;
extern ScriptList35 gRecipeListScript;
extern ScriptList126 gRecipeListCardsScript;
extern ScriptList2 gOv006_DialogScript;
extern ScriptList3 gPackInfoScript;
extern ScriptList2 gPackOpeningScript;
extern ScriptList5 gPackPageFrameScript;
extern ScriptList5 gRecipeFrameScript;
extern ScriptList10 gRecipeMenuScript;
extern ScriptList4 gShopInfoBackgroundScript;
extern ScriptList3 gShopPackPictureScript;
extern ScriptList25 gStaffRollPairGameScript;

extern u32 gDuelEffectsMainLightSetCommands[];
extern u32 gKeypadSceneCameraCommands[];
extern u32 gKeypadSceneEffectCommands0[];
extern u32 gKeypadSceneEffectCommands1[];
extern u32 gKeypadSceneLightSetCommands[];
extern u32 gModelViewCameraCommands[];
extern u32 gModelViewEffect0Commands[];
extern u32 gModelViewEffect1Commands[];
extern u32 gModelViewEffect2Commands[];
extern u32 gModelViewLightSetCommands[];
extern u32 gMonsterViewCameraCommands[];
extern u32 gMonsterViewLightSetCommands[];
extern u32 gPackPageFrameCameraCommands[];
extern u32 gPackPageFrameEffectCommands0[];
extern u32 gPackPageFrameEffectCommands1[];
extern u32 gPackPageFrameLightSetCommands[];
extern u32 gRecipeFrameMainBlendScript[];
extern u32 gShopInfoBackgroundCameraCommands[];
extern u32 gShopInfoBackgroundEffect0Commands[];
extern u32 gShopInfoBackgroundEffect1Commands[];
extern u32 gShopInfoBackgroundLightSetCommands[];
extern u32 gStaffRollPairGameCameraCommands[];
extern u32 gStaffRollPairGameEffectCommands[];
extern u32 gStaffRollPairGameLightSetCommands[];

#endif
