#ifndef GAME_SCRIPT_TABLES_H_
#define GAME_SCRIPT_TABLES_H_

#include "game/types.h"

extern int gLayerSpriteMappings[2];
extern int gScriptDefaultLimits[7];    /* default limits by object type */
extern u32 gObject3dState_TextureSkipMask;    /* textures to skip in the next model */
extern short gObject3dState_FirstRangeCount;
extern char gScriptCardPictureDir[12];
extern u32 gDuelEffectSubDetailUpdateLoop[43];
extern u32 gListPageApplyBackground[6];
extern u32 gListPagePictureUpdate[43];
extern u32 gModelViewModel1Pulse[45];
extern char gFile_m5553_g_anm_mdlanm_bin[];
extern char gPath_monplane_m6341_anm_narc[];
extern u32 gPackInfoModel0SelectMaterials[17];
extern u32 gPackPageListSpriteUpdate[29];
extern u32 gPopupLoadHiddenSprite[4];
extern u32 gPopupSpriteUpdate[29];
extern u32 gRecipeFrameSpriteUpdate[24];
extern u32 gRecipeListAnimatedSpriteUpdate[29];
extern u32 gRecipeListCardsSpriteUpdate[28];
extern u32 gRecipeMenuSpriteUpdate[29];

#endif /* GAME_SCRIPT_TABLES_H_ */
